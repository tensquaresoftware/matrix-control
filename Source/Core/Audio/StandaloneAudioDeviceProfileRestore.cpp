#include "Core/Audio/StandaloneAudioInputRouterDetail.h"
#include "Core/Audio/StandaloneAudioInputRouterInternal.h"

#include "Core/Audio/AudioDeviceProfiles.h"
#include "Core/PluginProcessor.h"

#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_audio_plugin_client/Standalone/juce_StandaloneFilterWindow.h>
#include <juce_data_structures/juce_data_structures.h>

namespace Core::StandaloneAudioInputRouterDetail
{
    namespace
    {
        enum class ProfileOpenResult
        {
            kOpenFailed,
            kDeviceNotReady,
            kOpened
        };

        juce::AudioDeviceManager::AudioDeviceSetup makeSetupFromProfile(
            const Core::AudioDeviceProfile& profile,
            juce::AudioDeviceManager::AudioDeviceSetup setup)
        {
            setup.inputDeviceName = profile.key.inputDeviceName;
            setup.outputDeviceName = profile.key.outputDeviceName;
            setup.useDefaultInputChannels = false;
            setup.useDefaultOutputChannels = false;
            return setup;
        }

        Core::AudioDeviceCapabilities capabilitiesFromOpenedDevice(juce::AudioIODevice& device)
        {
            Core::AudioDeviceCapabilities capabilities;
            capabilities.availableInputChannelCount = device.getInputChannelNames().size();
            capabilities.availableOutputChannelCount = device.getOutputChannelNames().size();
            capabilities.sampleRates = device.getAvailableSampleRates();
            capabilities.bufferSizes = device.getAvailableBufferSizes();
            return capabilities;
        }

        void applyValidatedProfileFields(juce::AudioDeviceManager::AudioDeviceSetup& setup,
                                         const Core::ValidatedAudioDeviceProfile& validated)
        {
            setup.inputChannels = validated.inputChannels;
            setup.outputChannels = validated.outputChannels;

            if (validated.applySampleRate)
                setup.sampleRate = validated.sampleRate;

            if (validated.applyBufferSize)
                setup.bufferSize = validated.bufferSize;
        }

        void touchProfileLastUsed(juce::Array<Core::AudioDeviceProfile> profiles,
                                  Core::AudioDeviceProfile profile)
        {
            profile.lastUsedUtcMs = juce::Time::currentTimeMillis();
            Core::saveAudioDeviceProfiles(Core::upsertProfileLru(std::move(profiles), profile));
        }

        bool refineOpenedProfileSetup(juce::StandalonePluginHolder& holder,
                                      const Core::AudioDeviceProfile& profile,
                                      juce::Array<Core::AudioDeviceProfile> profiles,
                                      bool touchLastUsedOnApply)
        {
            auto& deviceManager = holder.deviceManager;
            auto setup = deviceManager.getAudioDeviceSetup();
            auto* device = deviceManager.getCurrentAudioDevice();
            if (device == nullptr)
                return false;

            const auto capabilities = capabilitiesFromOpenedDevice(*device);
            if (! Core::doesOpenedDeviceFingerprintMatchProfileKey(
                    profile.key,
                    capabilities.availableInputChannelCount,
                    capabilities.availableOutputChannelCount))
            {
                persistHolderAudioSetup(holder);
                return true;
            }

            applyValidatedProfileFields(setup,
                                        Core::validateProfileAgainstCapabilities(profile, capabilities));

            if (deviceManager.setAudioDeviceSetup(setup, true).isEmpty() && touchLastUsedOnApply)
                touchProfileLastUsed(std::move(profiles), profile);

            // Keep the opened interface even if the refined apply fails.
            persistHolderAudioSetup(holder);
            return true;
        }

        /** Open the profile endpoints by name, then validate + apply its payload on the live device. */
        ProfileOpenResult openProfileAndRefine(juce::StandalonePluginHolder& holder,
                                               juce::Array<Core::AudioDeviceProfile> profiles,
                                               int profileIndex,
                                               bool touchLastUsedOnApply)
        {
            const auto profile = profiles.getReference(profileIndex);
            auto& deviceManager = holder.deviceManager;
            const auto setup = makeSetupFromProfile(profile, deviceManager.getAudioDeviceSetup());
            if (deviceManager.setAudioDeviceSetup(setup, true).isNotEmpty())
                return ProfileOpenResult::kOpenFailed;

            return refineOpenedProfileSetup(holder, profile, std::move(profiles), touchLastUsedOnApply)
                       ? ProfileOpenResult::kOpened
                       : ProfileOpenResult::kDeviceNotReady;
        }

        Core::AudioDeviceLiveEndpoints collectLiveEndpoints(juce::AudioDeviceManager& deviceManager)
        {
            const auto setup = deviceManager.getAudioDeviceSetup();
            return {
                .driverTypeName = deviceManager.getCurrentAudioDeviceType(),
                .availableInputNames = collectAvailableDeviceNames(deviceManager, true),
                .availableOutputNames = collectAvailableDeviceNames(deviceManager, false),
                .liveIdentity = { .outputDeviceName = setup.outputDeviceName,
                                  .inputDeviceName = setup.inputDeviceName },
            };
        }

        bool readVoluntaryLock(juce::StandalonePluginHolder& holder)
        {
            return holder.settings != nullptr
                && holder.settings->getBoolValue(Core::kPreferredAudioDeviceVoluntaryLockProperty, false);
        }

        void writeVoluntaryLock(juce::StandalonePluginHolder& holder, bool locked)
        {
            if (holder.settings == nullptr || readVoluntaryLock(holder) == locked)
                return;

            holder.settings->setValue(Core::kPreferredAudioDeviceVoluntaryLockProperty, locked);

            if (auto* propertiesFile = dynamic_cast<juce::PropertiesFile*>(holder.settings.get()))
                propertiesFile->saveIfNeeded();
        }

        juce::String deviceListSignature(const Core::AudioDeviceLiveEndpoints& live)
        {
            return live.driverTypeName + "|" + live.availableInputNames.joinIntoString("\n") + "|"
                + live.availableOutputNames.joinIntoString("\n");
        }

        bool& preferredRestoreInProgress()
        {
            static bool inProgress = false;
            return inProgress;
        }

        /** Device lists seen at the last failed open; device-change retries wait for a new scan. */
        juce::String& lastFailedPreferredRestoreSignature()
        {
            static juce::String signature;
            return signature;
        }
    }

    bool applyAvailableAudioDeviceProfileAtLaunch()
    {
        auto* holder = juce::StandalonePluginHolder::getInstance();
        if (holder == nullptr)
            return false;

        auto profiles = Core::loadAudioDeviceProfiles();
        if (profiles.isEmpty())
            return false;

        const auto plan = Core::planLaunchProfileOpen(
            profiles, collectLiveEndpoints(holder->deviceManager), readVoluntaryLock(*holder));
        if (plan.clearVoluntaryLockNow)
            writeVoluntaryLock(*holder, false);

        if (plan.profileIndex < 0)
            return false;

        // Do not wipe APVTS audioFromSourceId here. Profile payload never stores SYNTH FROM;
        // revive uses the absence stash when bound Input + catalogue still match.
        if (openProfileAndRefine(*holder, std::move(profiles), plan.profileIndex, plan.touchLastUsed)
            != ProfileOpenResult::kOpened)
        {
            return false;
        }

        if (plan.clearVoluntaryLockAfterOpen)
            writeVoluntaryLock(*holder, false);

        // Cover launch opens that do not re-enter the editor ADM listener.
        if (auto* processor = dynamic_cast<PluginProcessor*>(holder->processor.get()))
            processor->tryReviveSuspendedAudioFrom();

        return true;
    }

    class LaunchAudioDeviceProfileRestoreTimer final : public juce::Timer
    {
    public:
        void startSeries()
        {
            stopTimer();
            attemptIndex_ = 0;
            startTimer(delayMsForAttempt(0));
        }

    private:
        static constexpr int kMaxAttempts = 4;

        static int delayMsForAttempt(int attemptIndex) noexcept
        {
            constexpr int delaysMs[] = { 800, 1600, 3200, 5000 };
            return delaysMs[juce::jmin(attemptIndex, kMaxAttempts - 1)];
        }

        void timerCallback() override
        {
            stopTimer();

            if (applyAvailableAudioDeviceProfileAtLaunch())
                return;

            ++attemptIndex_;
            if (attemptIndex_ < kMaxAttempts)
                startTimer(delayMsForAttempt(attemptIndex_));
        }

        int attemptIndex_ = 0;
    };

    static LaunchAudioDeviceProfileRestoreTimer& launchProfileRestoreTimer()
    {
        static LaunchAudioDeviceProfileRestoreTimer timer;
        return timer;
    }

    void scheduleAvailableAudioDeviceProfileRestoreAtLaunch()
    {
        // Message-thread timer; safe to call from createPluginHolder on the message thread.
        launchProfileRestoreTimer().startSeries();
    }

    static bool runPreferredProfileRestore(PreferredRestoreTrigger trigger);

    /** Short bounded retries when the scan is incomplete or the returning interface is not openable yet. */
    class PreferredProfileRestoreRetryTimer final : public juce::Timer
    {
    public:
        void schedule(PreferredRestoreTrigger trigger)
        {
            stopTimer();
            attemptIndex_ = trigger == PreferredRestoreTrigger::kRetryTimer ? attemptIndex_ + 1 : 0;
            if (attemptIndex_ < kMaxAttempts)
            {
                startTimer(delayMsForAttempt(attemptIndex_));
                return;
            }

            // Queued behind the final revert's own change message, so that callback still skips
            // the failed device lists; the next real device change may then try again.
            juce::MessageManager::callAsync([] { lastFailedPreferredRestoreSignature() = {}; });
        }

    private:
        static constexpr int kMaxAttempts = 3;

        static int delayMsForAttempt(int attemptIndex) noexcept
        {
            constexpr int delaysMs[] = { 800, 1600, 3200 };
            return delaysMs[juce::jmin(attemptIndex, kMaxAttempts - 1)];
        }

        void timerCallback() override
        {
            stopTimer();
            runPreferredProfileRestore(PreferredRestoreTrigger::kRetryTimer);
        }

        int attemptIndex_ = 0;
    };

    static PreferredProfileRestoreRetryTimer& preferredRestoreRetryTimer()
    {
        static PreferredProfileRestoreRetryTimer timer;
        return timer;
    }

    static bool openPreferredOrKeepCurrentSetup(juce::StandalonePluginHolder& holder,
                                                juce::Array<Core::AudioDeviceProfile> profiles,
                                                int preferredIndex,
                                                const juce::String& listSignature)
    {
        const auto previousSetup = holder.deviceManager.getAudioDeviceSetup();
        if (openProfileAndRefine(holder, std::move(profiles), preferredIndex, true)
            == ProfileOpenResult::kOpened)
        {
            lastFailedPreferredRestoreSignature() = {};
            writeVoluntaryLock(holder, false);
            return true;
        }

        // Leave the user on the setup they had (None / fallback) rather than a half-open interface.
        holder.deviceManager.setAudioDeviceSetup(previousSetup, true);
        lastFailedPreferredRestoreSignature() = listSignature;
        return false;
    }

    static bool runPreferredProfileRestore(PreferredRestoreTrigger trigger)
    {
        auto* holder = juce::StandalonePluginHolder::getInstance();
        if (holder == nullptr || preferredRestoreInProgress())
            return false;

        const juce::ScopedValueSetter<bool> reentrancyGuard(preferredRestoreInProgress(), true);
        auto profiles = Core::loadAudioDeviceProfiles();
        const auto live = collectLiveEndpoints(holder->deviceManager);
        const auto decision = Core::decidePreferredProfileHotPlugRestore(
            profiles, live, readVoluntaryLock(*holder));
        if (decision.shouldClearVoluntaryLock)
            writeVoluntaryLock(*holder, false);

        if (! decision.shouldRestore)
        {
            lastFailedPreferredRestoreSignature() = {};
            if (decision.shouldDefer)
                preferredRestoreRetryTimer().schedule(trigger);
            return false;
        }

        const auto listSignature = deviceListSignature(live);
        if (! Core::shouldAttemptPreferredProfileRestore({
                .trigger = trigger,
                .deviceListSignature = listSignature,
                .lastFailedDeviceListSignature = lastFailedPreferredRestoreSignature(),
                .firstRunDefaultsAppliedThisSession = didApplySceneAudioSafetyDefaultsThisSession(),
            }))
        {
            return false;
        }

        if (openPreferredOrKeepCurrentSetup(*holder, std::move(profiles), decision.preferredIndex, listSignature))
            return true;

        preferredRestoreRetryTimer().schedule(trigger);
        return false;
    }

    bool tryRestorePreferredAudioDeviceProfileOnDeviceChange()
    {
        return runPreferredProfileRestore(PreferredRestoreTrigger::kDeviceChange);
    }

    void recordExplicitAudioDeviceChoice()
    {
        auto* holder = juce::StandalonePluginHolder::getInstance();
        if (holder == nullptr)
            return;

        // Called after a successful apply, so the live identity is what the user ended up on.
        const auto profiles = Core::loadAudioDeviceProfiles();
        const auto live = collectLiveEndpoints(holder->deviceManager);
        if (Core::shouldSetVoluntaryLockOnExplicitApply(profiles, live))
            writeVoluntaryLock(*holder, true);
        else if (Core::shouldClearVoluntaryLockOnExplicitApply(profiles, live))
            writeVoluntaryLock(*holder, false);
    }
}
