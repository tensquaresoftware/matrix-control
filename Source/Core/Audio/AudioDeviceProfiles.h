#pragma once

#include <limits>

#include <juce_core/juce_core.h>

#include "Core/Audio/AudioDevicePreferredSetup.h"

namespace Core
{
    /** Max retained profiles; eviction uses least-recently-used lastUsedUtcMs. */
    inline constexpr int kMaxAudioDeviceProfiles = 20;

    inline constexpr const char* kAudioDeviceProfilesFileName = "profiles.xml";
    inline constexpr const char* kAudioDeviceProfilesRootTag = "AudioDeviceProfiles";
    inline constexpr const char* kAudioDeviceProfileTag = "Profile";

    /**
        Strict composite identity for profile lookup (v1).
        Fingerprint = available channel-name counts (capability), not active-bit counts.
    */
    struct AudioDeviceProfileKey
    {
        juce::String driverTypeName;
        juce::String inputDeviceName;
        juce::String outputDeviceName;
        int availableInputChannelCount = 0;
        int availableOutputChannelCount = 0;
    };

    /** Persisted payload for one interface profile (never includes audioFromSourceId). */
    struct AudioDeviceProfile
    {
        AudioDeviceProfileKey key;
        juce::BigInteger inputChannels;
        juce::BigInteger outputChannels;
        double sampleRate = 0.0;
        int bufferSize = 0;
        juce::int64 lastUsedUtcMs = 0;
    };

    /** Live device capabilities used to validate / truncate a stored profile. */
    struct AudioDeviceCapabilities
    {
        int availableInputChannelCount = 0;
        int availableOutputChannelCount = 0;
        juce::Array<double> sampleRates;
        juce::Array<int> bufferSizes;
    };

    /** Validated subset of a profile safe to apply to the current device. */
    struct ValidatedAudioDeviceProfile
    {
        juce::BigInteger inputChannels;
        juce::BigInteger outputChannels;
        double sampleRate = 0.0;
        int bufferSize = 0;
        bool applySampleRate = false;
        bool applyBufferSize = false;
    };

    /** Normalize counts; Key v1 identity fields stay exact OS strings. */
    inline AudioDeviceProfileKey buildProfileKey(AudioDeviceProfileKey key) noexcept
    {
        key.availableInputChannelCount = juce::jmax(0, key.availableInputChannelCount);
        key.availableOutputChannelCount = juce::jmax(0, key.availableOutputChannelCount);
        return key;
    }

    inline bool keysMatch(const AudioDeviceProfileKey& a, const AudioDeviceProfileKey& b) noexcept
    {
        return a.driverTypeName == b.driverTypeName
            && a.inputDeviceName == b.inputDeviceName
            && a.outputDeviceName == b.outputDeviceName
            && a.availableInputChannelCount == b.availableInputChannelCount
            && a.availableOutputChannelCount == b.availableOutputChannelCount;
    }

    /** Skip save when both Input and Output endpoints are None. */
    inline bool shouldCaptureAudioDeviceProfile(const AudioDeviceProfileKey& key) noexcept
    {
        return key.inputDeviceName.isNotEmpty() || key.outputDeviceName.isNotEmpty();
    }

    /**
        Restore only after a seeded identity change to a non-None selection.
        First observation (window open) must not restore — use hasSeededIdentity=false.
    */
    inline bool shouldRestoreAudioDeviceProfile(bool hasSeededIdentity,
                                                const AudioDeviceIdentity& previous,
                                                const AudioDeviceIdentity& current) noexcept
    {
        if (! hasSeededIdentity)
            return false;

        if (! didAudioDeviceIdentityChange(previous, current))
            return false;

        return current.inputDeviceName.isNotEmpty() || current.outputDeviceName.isNotEmpty();
    }

    /**
        After an identity-change restore attempt: never overwrite an existing disk profile with
        live defaults when apply failed. Always persist after success or when no prior profile.
    */
    inline bool shouldPersistCapturedProfile(bool restoreAttempted,
                                             bool restoreSucceeded,
                                             bool hadExistingProfileForKey) noexcept
    {
        if (! restoreAttempted)
            return true;

        if (restoreSucceeded)
            return true;

        return ! hadExistingProfileForKey;
    }

    /** True when every non-empty endpoint name in the key is present in the live device lists. */
    inline bool areProfileEndpointDevicesAvailable(const AudioDeviceProfileKey& key,
                                                    const juce::String& currentDriverTypeName,
                                                    const juce::StringArray& availableInputNames,
                                                    const juce::StringArray& availableOutputNames) noexcept
    {
        if (! shouldCaptureAudioDeviceProfile(key))
            return false;

        // Live type unknown: wait for another launch retry rather than matching any driver.
        if (currentDriverTypeName.isEmpty())
            return false;

        if (key.driverTypeName.isNotEmpty() && key.driverTypeName != currentDriverTypeName)
            return false;

        if (key.inputDeviceName.isNotEmpty() && ! availableInputNames.contains(key.inputDeviceName))
            return false;

        if (key.outputDeviceName.isNotEmpty() && ! availableOutputNames.contains(key.outputDeviceName))
            return false;

        return true;
    }

    /** After the device is open: same available-channel counts as the stored key. */
    inline bool doesOpenedDeviceFingerprintMatchProfileKey(const AudioDeviceProfileKey& key,
                                                           int liveInputChannelCount,
                                                           int liveOutputChannelCount) noexcept
    {
        return key.availableInputChannelCount == juce::jmax(0, liveInputChannelCount)
            && key.availableOutputChannelCount == juce::jmax(0, liveOutputChannelCount);
    }

    /** First-run Criterion C already applied None: do not auto-open a remembered interface. */
    inline bool shouldScheduleAvailableAudioDeviceProfileRestoreAtLaunch(
        bool appliedFirstRunDefaults) noexcept
    {
        return ! appliedFirstRunDefaults;
    }

    struct CaptureLiveSetupAsProfileInput
    {
        bool hasSeededIdentity = false;
        bool restoreAttempted = false;
        bool restoreSucceeded = false;
        bool hadExistingProfileForKey = false;
        AudioDeviceProfileKey liveKey;
        bool userInitiated = true;
        bool liveKeyIsAbsolutePreferred = false;
    };

    /**
        Skip capture on first Audio Settings observation, when live available counts are still
        unknown (0/0), or after a failed identity restore that already has a disk row.
        Device-manager changes the user did not make (OS fallback, hot-plug) only refresh the
        absolute preferred profile, so a fallback never becomes the newest profile.
    */
    inline bool shouldCaptureLiveSetupAsProfile(const CaptureLiveSetupAsProfileInput& input) noexcept
    {
        if (! input.hasSeededIdentity)
            return false;

        if (! input.userInitiated && ! input.liveKeyIsAbsolutePreferred)
            return false;

        if (input.liveKey.availableInputChannelCount <= 0
            && input.liveKey.availableOutputChannelCount <= 0)
        {
            return false;
        }

        return shouldPersistCapturedProfile(input.restoreAttempted,
                                            input.restoreSucceeded,
                                            input.hadExistingProfileForKey);
    }

    /**
        Cold-start / launch: among profiles whose endpoints are currently available, pick the
        most recently used. Returns -1 when none qualify.
    */
    inline int findBestAvailableProfileIndex(const juce::Array<AudioDeviceProfile>& profiles,
                                             const juce::String& currentDriverTypeName,
                                             const juce::StringArray& availableInputNames,
                                             const juce::StringArray& availableOutputNames) noexcept
    {
        int bestIndex = -1;
        juce::int64 bestStamp = std::numeric_limits<juce::int64>::min();

        for (int i = 0; i < profiles.size(); ++i)
        {
            const auto& profile = profiles.getReference(i);
            if (! areProfileEndpointDevicesAvailable(profile.key,
                                                     currentDriverTypeName,
                                                     availableInputNames,
                                                     availableOutputNames))
            {
                continue;
            }

            if (bestIndex < 0 || profile.lastUsedUtcMs >= bestStamp)
            {
                bestIndex = i;
                bestStamp = profile.lastUsedUtcMs;
            }
        }

        return bestIndex;
    }

    /** Standalone holder settings key (outside profiles.xml) for the voluntary preferred lock. */
    inline constexpr const char* kPreferredAudioDeviceVoluntaryLockProperty =
        "preferredAudioDeviceVoluntaryLock";

    /** True when both Input and Output endpoint names are set (a complete interface pair). */
    inline bool profileHasBothEndpoints(const AudioDeviceProfileKey& key) noexcept
    {
        return key.inputDeviceName.isNotEmpty() && key.outputDeviceName.isNotEmpty();
    }

    /**
        Preferred profile for hot-plug / launch restore = newest lastUsedUtcMs among profiles with
        both endpoints set; availability is ignored. If none are complete, fall back to the absolute
        newest entry. Ties resolve like findBestAvailableProfileIndex (later entry wins). Returns -1
        when the store is empty.
    */
    inline int findPreferredProfileIndex(const juce::Array<AudioDeviceProfile>& profiles) noexcept
    {
        int bestDualIndex = -1;
        int bestAnyIndex = -1;

        for (int i = 0; i < profiles.size(); ++i)
        {
            const auto& profile = profiles.getReference(i);
            if (bestAnyIndex < 0
                || profile.lastUsedUtcMs >= profiles.getReference(bestAnyIndex).lastUsedUtcMs)
            {
                bestAnyIndex = i;
            }

            if (! profileHasBothEndpoints(profile.key))
                continue;

            if (bestDualIndex < 0
                || profile.lastUsedUtcMs >= profiles.getReference(bestDualIndex).lastUsedUtcMs)
            {
                bestDualIndex = i;
            }
        }

        return bestDualIndex >= 0 ? bestDualIndex : bestAnyIndex;
    }

    /**
        Capture may still upsert a one-sided fallback profile, but must not bump lastUsedUtcMs —
        otherwise a half-open OS fallback steals the preferred tip from a complete interface.
    */
    inline bool shouldBumpLastUsedOnProfileCapture(const AudioDeviceProfileKey& key) noexcept
    {
        return profileHasBothEndpoints(key);
    }

    /** Launch / hot-plug auto-open bumps lastUsed only when it opened the absolute preferred. */
    inline bool shouldTouchProfileLastUsedAfterAutoOpen(int openedIndex, int preferredIndex) noexcept
    {
        return openedIndex >= 0 && openedIndex == preferredIndex;
    }

    /** Live device-manager view used by preferred hot-plug / voluntary-lock decisions. */
    struct AudioDeviceLiveEndpoints
    {
        juce::String driverTypeName;
        juce::StringArray availableInputNames;
        juce::StringArray availableOutputNames;
        AudioDeviceIdentity liveIdentity;
    };

    enum class PreferredProfileAvailability
    {
        kScanIncomplete,
        kOtherDriverType,
        kMissing,
        kListed
    };

    /**
        Same incomplete-scan guard as areAudioDeviceNameListsStillIncomplete: unknown driver type
        or both lists empty. A one-sided empty list is a real absence (e.g. only the interface's
        input vanished), so a profile using that side classifies as missing.
    */
    inline bool areLiveDeviceListsIncomplete(const AudioDeviceLiveEndpoints& live) noexcept
    {
        return live.driverTypeName.isEmpty()
            || (live.availableInputNames.isEmpty() && live.availableOutputNames.isEmpty());
    }

    inline PreferredProfileAvailability classifyProfileAvailability(
        const AudioDeviceProfileKey& key,
        const AudioDeviceLiveEndpoints& live) noexcept
    {
        if (areLiveDeviceListsIncomplete(live))
            return PreferredProfileAvailability::kScanIncomplete;

        if (key.driverTypeName.isNotEmpty() && key.driverTypeName != live.driverTypeName)
            return PreferredProfileAvailability::kOtherDriverType;

        return areProfileEndpointDevicesAvailable(key,
                                                  live.driverTypeName,
                                                  live.availableInputNames,
                                                  live.availableOutputNames)
                   ? PreferredProfileAvailability::kListed
                   : PreferredProfileAvailability::kMissing;
    }

    inline bool isLiveIdentityOnProfileEndpoints(const AudioDeviceProfileKey& key,
                                                 const AudioDeviceIdentity& liveIdentity) noexcept
    {
        return liveIdentity.inputDeviceName == key.inputDeviceName
            && liveIdentity.outputDeviceName == key.outputDeviceName;
    }

    struct PreferredProfileHotPlugDecision
    {
        int preferredIndex = -1;
        bool shouldDefer = false;
        bool shouldRestore = false;
        bool shouldClearVoluntaryLock = false;
    };

    /**
        Standalone audio-device change: reopen the absolute preferred profile when it is listed
        again and the live endpoints are elsewhere (None or another device), unless the user
        voluntarily picked something else while it was listed. Incomplete scans defer; a missing
        preferred releases the voluntary lock.
    */
    inline PreferredProfileHotPlugDecision decidePreferredProfileHotPlugRestore(
        const juce::Array<AudioDeviceProfile>& profiles,
        const AudioDeviceLiveEndpoints& live,
        bool voluntaryLockActive) noexcept
    {
        PreferredProfileHotPlugDecision decision;
        decision.preferredIndex = findPreferredProfileIndex(profiles);
        if (decision.preferredIndex < 0)
            return decision;

        const auto& key = profiles.getReference(decision.preferredIndex).key;
        switch (classifyProfileAvailability(key, live))
        {
            case PreferredProfileAvailability::kScanIncomplete:
                decision.shouldDefer = true;
                return decision;
            case PreferredProfileAvailability::kOtherDriverType:
                return decision;
            case PreferredProfileAvailability::kMissing:
                decision.shouldClearVoluntaryLock = voluntaryLockActive;
                return decision;
            case PreferredProfileAvailability::kListed:
                break;
        }

        decision.shouldRestore = ! voluntaryLockActive
            && ! isLiveIdentityOnProfileEndpoints(key, live.liveIdentity);
        return decision;
    }

    /**
        After a successful explicit Settings AUDIO apply: lock only when the preferred is listed
        and the user ended up elsewhere (chose something other than the preferred endpoints).
    */
    inline bool shouldSetVoluntaryLockOnExplicitApply(const juce::Array<AudioDeviceProfile>& profiles,
                                                      const AudioDeviceLiveEndpoints& live) noexcept
    {
        const int preferredIndex = findPreferredProfileIndex(profiles);
        if (preferredIndex < 0)
            return false;

        const auto& key = profiles.getReference(preferredIndex).key;
        return classifyProfileAvailability(key, live) == PreferredProfileAvailability::kListed
            && ! isLiveIdentityOnProfileEndpoints(key, live.liveIdentity);
    }

    /**
        After a successful explicit Settings AUDIO apply: clear the lock when the preferred is
        listed and the user landed back on those endpoints.
    */
    inline bool shouldClearVoluntaryLockOnExplicitApply(const juce::Array<AudioDeviceProfile>& profiles,
                                                        const AudioDeviceLiveEndpoints& live) noexcept
    {
        const int preferredIndex = findPreferredProfileIndex(profiles);
        if (preferredIndex < 0)
            return false;

        const auto& key = profiles.getReference(preferredIndex).key;
        return classifyProfileAvailability(key, live) == PreferredProfileAvailability::kListed
            && isLiveIdentityOnProfileEndpoints(key, live.liveIdentity);
    }

    /** Non-user capture gate input: is the live key the absolute preferred profile? */
    inline bool isProfileKeyAbsolutePreferred(const juce::Array<AudioDeviceProfile>& profiles,
                                              const AudioDeviceProfileKey& key) noexcept
    {
        const int preferredIndex = findPreferredProfileIndex(profiles);
        return preferredIndex >= 0 && keysMatch(profiles.getReference(preferredIndex).key, key);
    }

    struct LaunchProfileOpenPlan
    {
        int profileIndex = -1;
        bool touchLastUsed = false;
        bool clearVoluntaryLockNow = false;
        bool clearVoluntaryLockAfterOpen = false;
    };

    /**
        Launch: open the best available profile; bump lastUsed (and release the lock once open)
        only when that is the absolute preferred. A missing preferred releases the lock now.
        When the voluntary lock is active, do not force-open the preferred (same rule as hot-plug).
    */
    inline LaunchProfileOpenPlan planLaunchProfileOpen(const juce::Array<AudioDeviceProfile>& profiles,
                                                       const AudioDeviceLiveEndpoints& live,
                                                       bool voluntaryLockActive) noexcept
    {
        const auto preferred = decidePreferredProfileHotPlugRestore(profiles, live, voluntaryLockActive);

        LaunchProfileOpenPlan plan;
        plan.clearVoluntaryLockNow = preferred.shouldClearVoluntaryLock;
        plan.profileIndex = findBestAvailableProfileIndex(profiles,
                                                          live.driverTypeName,
                                                          live.availableInputNames,
                                                          live.availableOutputNames);

        // Locked away from preferred: leave the holder setup alone (quit/relaunch must not steal).
        if (voluntaryLockActive && plan.profileIndex >= 0
            && plan.profileIndex == preferred.preferredIndex)
        {
            plan.profileIndex = -1;
        }

        plan.touchLastUsed =
            shouldTouchProfileLastUsedAfterAutoOpen(plan.profileIndex, preferred.preferredIndex);
        plan.clearVoluntaryLockAfterOpen = plan.touchLastUsed;
        return plan;
    }

    enum class PreferredRestoreTrigger
    {
        kDeviceChange,
        kRetryTimer
    };

    struct PreferredRestoreAttemptInput
    {
        PreferredRestoreTrigger trigger = PreferredRestoreTrigger::kDeviceChange;
        juce::String deviceListSignature;
        juce::String lastFailedDeviceListSignature;
        bool firstRunDefaultsAppliedThisSession = false;
    };

    /**
        Gate an actual reopen once the hot-plug decision says restore. First-run Criterion C keeps
        None for the whole session. Device-change triggers skip device lists that already failed
        (the revert's own change message must not loop); the bounded retry timer may retry them.
    */
    inline bool shouldAttemptPreferredProfileRestore(const PreferredRestoreAttemptInput& input) noexcept
    {
        if (input.firstRunDefaultsAppliedThisSession)
            return false;

        if (input.trigger == PreferredRestoreTrigger::kRetryTimer)
            return true;

        return input.lastFailedDeviceListSignature.isEmpty()
            || input.deviceListSignature != input.lastFailedDeviceListSignature;
    }

    inline juce::BigInteger truncateChannelBits(juce::BigInteger bits, int availableCount) noexcept
    {
        if (availableCount <= 0)
        {
            bits.clear();
            return bits;
        }

        const int highest = bits.getHighestBit();
        for (int bit = availableCount; bit <= highest; ++bit)
            bits.clearBit(bit);

        return bits;
    }

    inline bool sampleRateSupported(double sampleRate, const juce::Array<double>& rates) noexcept
    {
        if (sampleRate <= 0.0)
            return false;

        for (const auto rate : rates)
        {
            if (juce::approximatelyEqual(rate, sampleRate))
                return true;
        }

        return false;
    }

    inline bool bufferSizeSupported(int bufferSize, const juce::Array<int>& sizes) noexcept
    {
        return bufferSize > 0 && sizes.contains(bufferSize);
    }

    /** Truncate channel bits; skip unsupported rate/buffer (leave apply flags false). */
    inline ValidatedAudioDeviceProfile validateProfileAgainstCapabilities(
        const AudioDeviceProfile& profile,
        const AudioDeviceCapabilities& capabilities) noexcept
    {
        ValidatedAudioDeviceProfile validated;
        validated.inputChannels = truncateChannelBits(profile.inputChannels,
                                                      capabilities.availableInputChannelCount);
        validated.outputChannels = truncateChannelBits(profile.outputChannels,
                                                       capabilities.availableOutputChannelCount);

        if (sampleRateSupported(profile.sampleRate, capabilities.sampleRates))
        {
            validated.sampleRate = profile.sampleRate;
            validated.applySampleRate = true;
        }

        if (bufferSizeSupported(profile.bufferSize, capabilities.bufferSizes))
        {
            validated.bufferSize = profile.bufferSize;
            validated.applyBufferSize = true;
        }

        return validated;
    }

    inline int findProfileIndex(const juce::Array<AudioDeviceProfile>& profiles,
                                const AudioDeviceProfileKey& key) noexcept
    {
        for (int i = 0; i < profiles.size(); ++i)
        {
            if (keysMatch(profiles.getReference(i).key, key))
                return i;
        }

        return -1;
    }

    /** lastUsed stamp to write on capture: "now" for complete pairs; keep existing (or 0) otherwise. */
    inline juce::int64 lastUsedUtcMsForProfileCapture(const AudioDeviceProfileKey& key,
                                                      const juce::Array<AudioDeviceProfile>& existingProfiles,
                                                      juce::int64 nowUtcMs) noexcept
    {
        if (shouldBumpLastUsedOnProfileCapture(key))
            return nowUtcMs;

        const int existingIndex = findProfileIndex(existingProfiles, key);
        return existingIndex >= 0 ? existingProfiles.getReference(existingIndex).lastUsedUtcMs
                                  : static_cast<juce::int64>(0);
    }

    /**
        Upsert by exact key, touch lastUsed, then evict LRU until size <= maxProfiles.
        Never exceeds the cap after return.
    */
    inline juce::Array<AudioDeviceProfile> upsertProfileLru(
        juce::Array<AudioDeviceProfile> profiles,
        AudioDeviceProfile incoming,
        int maxProfiles = kMaxAudioDeviceProfiles)
    {
        const int existing = findProfileIndex(profiles, incoming.key);
        if (existing >= 0)
            profiles.set(existing, incoming);
        else
            profiles.add(incoming);

        const int cap = juce::jmax(1, maxProfiles);
        while (profiles.size() > cap)
        {
            int oldestIndex = 0;
            auto oldestStamp = profiles.getReference(0).lastUsedUtcMs;

            for (int i = 1; i < profiles.size(); ++i)
            {
                const auto stamp = profiles.getReference(i).lastUsedUtcMs;
                if (stamp < oldestStamp)
                {
                    oldestStamp = stamp;
                    oldestIndex = i;
                }
            }

            profiles.remove(oldestIndex);
        }

        return profiles;
    }

    /** Keep one entry per exact key; prefer the highest lastUsedUtcMs. */
    inline juce::Array<AudioDeviceProfile> collapseDuplicateProfilesByKey(
        const juce::Array<AudioDeviceProfile>& profiles)
    {
        juce::Array<AudioDeviceProfile> collapsed;

        for (const auto& profile : profiles)
        {
            const int existing = findProfileIndex(collapsed, profile.key);
            if (existing < 0)
            {
                collapsed.add(profile);
                continue;
            }

            if (profile.lastUsedUtcMs >= collapsed.getReference(existing).lastUsedUtcMs)
                collapsed.set(existing, profile);
        }

        return collapsed;
    }

    juce::File getAudioDeviceProfilesStoreFile();
    juce::Array<AudioDeviceProfile> loadAudioDeviceProfilesFromFile(const juce::File& storeFile);
    bool saveAudioDeviceProfilesToFile(const juce::File& storeFile,
                                       const juce::Array<AudioDeviceProfile>& profiles);
    juce::Array<AudioDeviceProfile> loadAudioDeviceProfiles();
    bool saveAudioDeviceProfiles(const juce::Array<AudioDeviceProfile>& profiles);
}
