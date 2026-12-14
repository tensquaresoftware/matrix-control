#include <juce_core/juce_core.h>

#include "Core/Audio/AudioDeviceProfiles.h"

class AudioDeviceProfilesHotPlugTests : public juce::UnitTest
{
public:
    AudioDeviceProfilesHotPlugTests() : juce::UnitTest("AudioDeviceProfilesHotPlug") {}

    void runTest() override
    {
        findPreferred_picksAbsoluteNewestIgnoringAvailability();
        findPreferred_prefersCompletePairOverNewerOneSided();
        findPreferred_prefersCompletePairOverNewerOutputOnly();
        findPreferred_fallsBackToNewestAmongOneSidedOnly();
        captureLastUsed_bumpsOnlyCompleteEndpointPairs();
        autoOpenTouch_onlyForPreferredProfile();
        hotPlug_restoresWhenPreferredReturnsToNoneOrOtherDevice();
        hotPlug_skipsWhenVoluntaryLockActive();
        hotPlug_noOpWhenAlreadyOnPreferred();
        hotPlug_defersWhileScanIncomplete();
        hotPlug_oneSidedEmptyListIsMissingNotDeferred();
        hotPlug_restoresWhenLiveOnlyHalfMatchesPreferred();
        hotPlug_singleEndpointPreferredIgnoresUnusedSideList();
        hotPlug_preferredMissingSkipsAndReleasesLock();
        hotPlug_otherDriverTypeKeepsLockWithoutRestore();
        hotPlug_emptyStoreDoesNothing();
        voluntaryLock_setOnlyWhilePreferredListed();
        voluntaryLock_clearWhenExplicitApplyLandsOnPreferred();
        launchPlan_opensFallbackWithoutTouchWhilePreferredMissing();
        launchPlan_opensPreferredWithTouchWhenListed();
        launchPlan_skipsPreferredWhenVoluntaryLockActive();
        restoreGate_skipsFailedListsOnDeviceChangeOnly();
        restoreGate_skipsFirstRunSession();
        captureGate_nonUserChangeOnlyRefreshesAbsolutePreferred();
    }

private:
    static Core::AudioDeviceProfile makeProfile(const juce::String& deviceName,
                                                int channelCount,
                                                juce::int64 lastUsed)
    {
        Core::AudioDeviceProfile profile;
        profile.key = Core::buildProfileKey({
            .driverTypeName = "CoreAudio",
            .inputDeviceName = deviceName,
            .outputDeviceName = deviceName,
            .availableInputChannelCount = channelCount,
            .availableOutputChannelCount = channelCount,
        });
        profile.inputChannels.setBit(0);
        profile.outputChannels.setBit(0);
        profile.sampleRate = 48000.0;
        profile.bufferSize = 256;
        profile.lastUsedUtcMs = lastUsed;
        return profile;
    }

    static juce::Array<Core::AudioDeviceProfile> makeScarlettPreferredStore()
    {
        juce::Array<Core::AudioDeviceProfile> profiles;
        profiles.add(makeProfile("BlackHole", 2, 100));
        profiles.add(makeProfile("Scarlett", 6, 300));
        profiles.add(makeProfile("MacBook", 2, 200));
        return profiles;
    }

    static Core::AudioDeviceLiveEndpoints makeLive(const juce::StringArray& listedNames,
                                                   const juce::String& liveInput,
                                                   const juce::String& liveOutput)
    {
        return {
            .driverTypeName = "CoreAudio",
            .availableInputNames = listedNames,
            .availableOutputNames = listedNames,
            .liveIdentity = { .outputDeviceName = liveOutput, .inputDeviceName = liveInput },
        };
    }

    static juce::StringArray namesWithScarlett()
    {
        return juce::StringArray("BlackHole", "Scarlett");
    }

    static juce::StringArray namesWithoutScarlett()
    {
        return juce::StringArray("BlackHole");
    }

    void findPreferred_picksAbsoluteNewestIgnoringAvailability()
    {
        beginTest("findPreferred_picksAbsoluteNewestIgnoringAvailability");

        // Arrange
        const auto profiles = makeScarlettPreferredStore();

        // Act
        const int preferred = Core::findPreferredProfileIndex(profiles);
        const int bestAvailable = Core::findBestAvailableProfileIndex(
            profiles, "CoreAudio", namesWithoutScarlett(), namesWithoutScarlett());

        // Assert
        expectEquals(preferred, 1);
        expectEquals(bestAvailable, 0);
        expectEquals(Core::findPreferredProfileIndex({}), -1);
    }

    void findPreferred_prefersCompletePairOverNewerOneSided()
    {
        beginTest("findPreferred_prefersCompletePairOverNewerOneSided");

        // Arrange — smoke regression: BlackHole input-only newer than Scarlett dual must not win.
        juce::Array<Core::AudioDeviceProfile> profiles;
        profiles.add(makeProfile("Scarlett", 6, 300));
        auto oneSidedBlackHole = makeProfile("BlackHole", 2, 999);
        oneSidedBlackHole.key.outputDeviceName = {};
        oneSidedBlackHole.key.availableOutputChannelCount = 0;
        profiles.add(oneSidedBlackHole);

        // Act / Assert
        expectEquals(Core::findPreferredProfileIndex(profiles), 0);

        const auto decision = Core::decidePreferredProfileHotPlugRestore(
            profiles, makeLive(namesWithScarlett(), "BlackHole", {}), false);
        expect(decision.shouldRestore);
        expectEquals(decision.preferredIndex, 0);
    }

    void findPreferred_prefersCompletePairOverNewerOutputOnly()
    {
        beginTest("findPreferred_prefersCompletePairOverNewerOutputOnly");

        // Arrange — output-only incomplete must not beat a complete pair either.
        juce::Array<Core::AudioDeviceProfile> profiles;
        profiles.add(makeProfile("Scarlett", 6, 300));
        auto outputOnly = makeProfile("Speakers", 2, 999);
        outputOnly.key.inputDeviceName = {};
        outputOnly.key.availableInputChannelCount = 0;
        profiles.add(outputOnly);

        expectEquals(Core::findPreferredProfileIndex(profiles), 0);
        expect(! Core::shouldBumpLastUsedOnProfileCapture(outputOnly.key));
        // Existing one-sided keeps its stamp; brand-new one-sided stays at 0 (no tip bump).
        expectEquals(Core::lastUsedUtcMsForProfileCapture(outputOnly.key, profiles, 5000),
                     static_cast<juce::int64>(999));
        expectEquals(Core::lastUsedUtcMsForProfileCapture(outputOnly.key, {}, 5000),
                     static_cast<juce::int64>(0));
    }

    void findPreferred_fallsBackToNewestAmongOneSidedOnly()
    {
        beginTest("findPreferred_fallsBackToNewestAmongOneSidedOnly");

        juce::Array<Core::AudioDeviceProfile> profiles;
        auto olderInputOnly = makeProfile("BlackHole", 2, 100);
        olderInputOnly.key.outputDeviceName = {};
        olderInputOnly.key.availableOutputChannelCount = 0;
        profiles.add(olderInputOnly);

        auto newerInputOnly = makeProfile("MacBook Mic", 1, 200);
        newerInputOnly.key.outputDeviceName = {};
        newerInputOnly.key.availableOutputChannelCount = 0;
        profiles.add(newerInputOnly);

        expectEquals(Core::findPreferredProfileIndex(profiles), 1);
    }

    void captureLastUsed_bumpsOnlyCompleteEndpointPairs()
    {
        beginTest("captureLastUsed_bumpsOnlyCompleteEndpointPairs");

        const auto store = makeScarlettPreferredStore();
        const auto dualKey = store.getReference(1).key;
        auto oneSidedKey = store.getReference(0).key;
        oneSidedKey.outputDeviceName = {};
        oneSidedKey.availableOutputChannelCount = 0;

        expect(Core::shouldBumpLastUsedOnProfileCapture(dualKey));
        expect(! Core::shouldBumpLastUsedOnProfileCapture(oneSidedKey));
        expectEquals(Core::lastUsedUtcMsForProfileCapture(dualKey, store, 5000),
                     static_cast<juce::int64>(5000));
        expectEquals(Core::lastUsedUtcMsForProfileCapture(oneSidedKey, store, 5000),
                     static_cast<juce::int64>(0));

        juce::Array<Core::AudioDeviceProfile> withExistingOneSided;
        auto existing = makeProfile("BlackHole", 2, 77);
        existing.key.outputDeviceName = {};
        existing.key.availableOutputChannelCount = 0;
        withExistingOneSided.add(existing);
        expectEquals(Core::lastUsedUtcMsForProfileCapture(existing.key, withExistingOneSided, 5000),
                     static_cast<juce::int64>(77));
    }

    void autoOpenTouch_onlyForPreferredProfile()
    {
        beginTest("autoOpenTouch_onlyForPreferredProfile");

        expect(Core::shouldTouchProfileLastUsedAfterAutoOpen(1, 1));
        expect(! Core::shouldTouchProfileLastUsedAfterAutoOpen(0, 1));
        expect(! Core::shouldTouchProfileLastUsedAfterAutoOpen(-1, -1));
    }

    void hotPlug_restoresWhenPreferredReturnsToNoneOrOtherDevice()
    {
        beginTest("hotPlug_restoresWhenPreferredReturnsToNoneOrOtherDevice");

        // Arrange
        const auto profiles = makeScarlettPreferredStore();

        // Act
        const auto fromNone = Core::decidePreferredProfileHotPlugRestore(
            profiles, makeLive(namesWithScarlett(), {}, {}), false);
        const auto fromBlackHole = Core::decidePreferredProfileHotPlugRestore(
            profiles, makeLive(namesWithScarlett(), "BlackHole", "BlackHole"), false);

        // Assert
        expect(fromNone.shouldRestore);
        expectEquals(fromNone.preferredIndex, 1);
        expect(! fromNone.shouldDefer);
        expect(fromBlackHole.shouldRestore);
        expect(! fromBlackHole.shouldClearVoluntaryLock);
    }

    void hotPlug_skipsWhenVoluntaryLockActive()
    {
        beginTest("hotPlug_skipsWhenVoluntaryLockActive");

        const auto decision = Core::decidePreferredProfileHotPlugRestore(
            makeScarlettPreferredStore(), makeLive(namesWithScarlett(), "BlackHole", "BlackHole"), true);

        expect(! decision.shouldRestore);
        expect(! decision.shouldDefer);
        expect(! decision.shouldClearVoluntaryLock);
    }

    void hotPlug_noOpWhenAlreadyOnPreferred()
    {
        beginTest("hotPlug_noOpWhenAlreadyOnPreferred");

        const auto decision = Core::decidePreferredProfileHotPlugRestore(
            makeScarlettPreferredStore(), makeLive(namesWithScarlett(), "Scarlett", "Scarlett"), false);

        expect(! decision.shouldRestore);
        expect(! decision.shouldDefer);
    }

    void hotPlug_defersWhileScanIncomplete()
    {
        beginTest("hotPlug_defersWhileScanIncomplete");

        // Arrange
        const auto profiles = makeScarlettPreferredStore();
        auto noDriver = makeLive(namesWithScarlett(), {}, {});
        noDriver.driverTypeName = {};

        // Act
        const auto bothEmpty = Core::decidePreferredProfileHotPlugRestore(
            profiles, makeLive({}, {}, {}), true);
        const auto unknownDriver = Core::decidePreferredProfileHotPlugRestore(profiles, noDriver, false);

        // Assert
        expect(bothEmpty.shouldDefer);
        expect(! bothEmpty.shouldRestore);
        expect(! bothEmpty.shouldClearVoluntaryLock);
        expect(unknownDriver.shouldDefer);
    }

    void hotPlug_oneSidedEmptyListIsMissingNotDeferred()
    {
        beginTest("hotPlug_oneSidedEmptyListIsMissingNotDeferred");

        // Arrange
        auto outputsGone = makeLive(namesWithScarlett(), {}, {});
        outputsGone.availableOutputNames = {};

        // Act
        const auto decision = Core::decidePreferredProfileHotPlugRestore(
            makeScarlettPreferredStore(), outputsGone, true);

        // Assert
        expect(! decision.shouldDefer);
        expect(! decision.shouldRestore);
        expect(decision.shouldClearVoluntaryLock);
    }

    void hotPlug_restoresWhenLiveOnlyHalfMatchesPreferred()
    {
        beginTest("hotPlug_restoresWhenLiveOnlyHalfMatchesPreferred");

        const auto decision = Core::decidePreferredProfileHotPlugRestore(
            makeScarlettPreferredStore(), makeLive(namesWithScarlett(), "Scarlett", "BlackHole"), false);

        expect(decision.shouldRestore);
        expect(! decision.shouldDefer);
    }

    void hotPlug_singleEndpointPreferredIgnoresUnusedSideList()
    {
        beginTest("hotPlug_singleEndpointPreferredIgnoresUnusedSideList");

        // Arrange
        auto inputOnly = makeProfile("Scarlett", 6, 400);
        inputOnly.key.outputDeviceName = {};
        juce::Array<Core::AudioDeviceProfile> profiles;
        profiles.add(inputOnly);

        auto scarlettInputListed = makeLive(namesWithScarlett(), {}, {});
        scarlettInputListed.availableOutputNames = {};
        auto scarlettInputGone = makeLive({}, {}, {});
        scarlettInputGone.availableOutputNames = namesWithScarlett();

        // Act
        const auto listed = Core::decidePreferredProfileHotPlugRestore(profiles, scarlettInputListed, false);
        const auto missing = Core::decidePreferredProfileHotPlugRestore(profiles, scarlettInputGone, true);

        // Assert
        expect(listed.shouldRestore);
        expect(! listed.shouldDefer);
        expect(! missing.shouldDefer);
        expect(! missing.shouldRestore);
        expect(missing.shouldClearVoluntaryLock);
    }

    void hotPlug_preferredMissingSkipsAndReleasesLock()
    {
        beginTest("hotPlug_preferredMissingSkipsAndReleasesLock");

        const auto profiles = makeScarlettPreferredStore();
        const auto live = makeLive(namesWithoutScarlett(), "BlackHole", "BlackHole");

        const auto locked = Core::decidePreferredProfileHotPlugRestore(profiles, live, true);
        const auto unlocked = Core::decidePreferredProfileHotPlugRestore(profiles, live, false);

        expect(! locked.shouldRestore);
        expect(! locked.shouldDefer);
        expect(locked.shouldClearVoluntaryLock);
        expect(! unlocked.shouldRestore);
        expect(! unlocked.shouldClearVoluntaryLock);
    }

    void hotPlug_otherDriverTypeKeepsLockWithoutRestore()
    {
        beginTest("hotPlug_otherDriverTypeKeepsLockWithoutRestore");

        auto live = makeLive(namesWithScarlett(), {}, {});
        live.driverTypeName = "ASIO";

        const auto decision = Core::decidePreferredProfileHotPlugRestore(
            makeScarlettPreferredStore(), live, true);

        expect(! decision.shouldRestore);
        expect(! decision.shouldDefer);
        expect(! decision.shouldClearVoluntaryLock);
    }

    void hotPlug_emptyStoreDoesNothing()
    {
        beginTest("hotPlug_emptyStoreDoesNothing");

        const auto decision = Core::decidePreferredProfileHotPlugRestore(
            {}, makeLive(namesWithScarlett(), {}, {}), true);

        expectEquals(decision.preferredIndex, -1);
        expect(! decision.shouldRestore);
        expect(! decision.shouldDefer);
        expect(! decision.shouldClearVoluntaryLock);
    }

    void voluntaryLock_setOnlyWhilePreferredListed()
    {
        beginTest("voluntaryLock_setOnlyWhilePreferredListed");

        const auto profiles = makeScarlettPreferredStore();

        expect(Core::shouldSetVoluntaryLockOnExplicitApply(
            profiles, makeLive(namesWithScarlett(), {}, {})));
        expect(Core::shouldSetVoluntaryLockOnExplicitApply(
            profiles, makeLive(namesWithScarlett(), "BlackHole", "BlackHole")));
        expect(! Core::shouldSetVoluntaryLockOnExplicitApply(
            profiles, makeLive(namesWithScarlett(), "Scarlett", "Scarlett")));
        expect(! Core::shouldSetVoluntaryLockOnExplicitApply(
            profiles, makeLive(namesWithoutScarlett(), {}, {})));
        expect(! Core::shouldSetVoluntaryLockOnExplicitApply(profiles, makeLive({}, {}, {})));
        expect(! Core::shouldSetVoluntaryLockOnExplicitApply({}, makeLive(namesWithScarlett(), {}, {})));
    }

    void voluntaryLock_clearWhenExplicitApplyLandsOnPreferred()
    {
        beginTest("voluntaryLock_clearWhenExplicitApplyLandsOnPreferred");

        const auto profiles = makeScarlettPreferredStore();

        expect(Core::shouldClearVoluntaryLockOnExplicitApply(
            profiles, makeLive(namesWithScarlett(), "Scarlett", "Scarlett")));
        expect(! Core::shouldClearVoluntaryLockOnExplicitApply(
            profiles, makeLive(namesWithScarlett(), "BlackHole", "BlackHole")));
        expect(! Core::shouldClearVoluntaryLockOnExplicitApply(
            profiles, makeLive(namesWithoutScarlett(), {}, {})));
        expect(! Core::shouldClearVoluntaryLockOnExplicitApply(
            profiles, makeLive(namesWithScarlett(), {}, {})));
        expect(! Core::shouldClearVoluntaryLockOnExplicitApply({}, makeLive(namesWithScarlett(), "Scarlett", "Scarlett")));
    }

    void launchPlan_opensFallbackWithoutTouchWhilePreferredMissing()
    {
        beginTest("launchPlan_opensFallbackWithoutTouchWhilePreferredMissing");

        const auto plan = Core::planLaunchProfileOpen(
            makeScarlettPreferredStore(), makeLive(namesWithoutScarlett(), {}, {}), true);

        expectEquals(plan.profileIndex, 0);
        expect(! plan.touchLastUsed);
        expect(plan.clearVoluntaryLockNow);
        expect(! plan.clearVoluntaryLockAfterOpen);
    }

    void launchPlan_opensPreferredWithTouchWhenListed()
    {
        beginTest("launchPlan_opensPreferredWithTouchWhenListed");

        const auto plan = Core::planLaunchProfileOpen(
            makeScarlettPreferredStore(), makeLive(namesWithScarlett(), {}, {}), false);

        expectEquals(plan.profileIndex, 1);
        expect(plan.touchLastUsed);
        expect(! plan.clearVoluntaryLockNow);
        expect(plan.clearVoluntaryLockAfterOpen);
    }

    void launchPlan_skipsPreferredWhenVoluntaryLockActive()
    {
        beginTest("launchPlan_skipsPreferredWhenVoluntaryLockActive");

        const auto plan = Core::planLaunchProfileOpen(
            makeScarlettPreferredStore(), makeLive(namesWithScarlett(), "BlackHole", "BlackHole"), true);

        expectEquals(plan.profileIndex, -1);
        expect(! plan.touchLastUsed);
        expect(! plan.clearVoluntaryLockNow);
        expect(! plan.clearVoluntaryLockAfterOpen);
    }

    void restoreGate_skipsFailedListsOnDeviceChangeOnly()
    {
        beginTest("restoreGate_skipsFailedListsOnDeviceChangeOnly");

        Core::PreferredRestoreAttemptInput input;
        input.deviceListSignature = "CoreAudio|Scarlett";
        input.lastFailedDeviceListSignature = "CoreAudio|Scarlett";

        expect(! Core::shouldAttemptPreferredProfileRestore(input));

        input.trigger = Core::PreferredRestoreTrigger::kRetryTimer;
        expect(Core::shouldAttemptPreferredProfileRestore(input));

        input.trigger = Core::PreferredRestoreTrigger::kDeviceChange;
        input.deviceListSignature = "CoreAudio|Scarlett|BlackHole";
        expect(Core::shouldAttemptPreferredProfileRestore(input));

        input.lastFailedDeviceListSignature = {};
        expect(Core::shouldAttemptPreferredProfileRestore(input));
    }

    void restoreGate_skipsFirstRunSession()
    {
        beginTest("restoreGate_skipsFirstRunSession");

        Core::PreferredRestoreAttemptInput input;
        input.deviceListSignature = "CoreAudio|Scarlett";
        input.firstRunDefaultsAppliedThisSession = true;

        expect(! Core::shouldAttemptPreferredProfileRestore(input));

        input.trigger = Core::PreferredRestoreTrigger::kRetryTimer;
        expect(! Core::shouldAttemptPreferredProfileRestore(input));
    }

    void captureGate_nonUserChangeOnlyRefreshesAbsolutePreferred()
    {
        beginTest("captureGate_nonUserChangeOnlyRefreshesAbsolutePreferred");

        // Arrange
        const auto profiles = makeScarlettPreferredStore();
        const auto scarlettKey = profiles.getReference(1).key;
        const auto blackHoleKey = profiles.getReference(0).key;
        Core::CaptureLiveSetupAsProfileInput input;
        input.hasSeededIdentity = true;
        input.liveKey = blackHoleKey;

        // Act + Assert
        expect(Core::isProfileKeyAbsolutePreferred(profiles, scarlettKey));
        expect(! Core::isProfileKeyAbsolutePreferred(profiles, blackHoleKey));
        expect(! Core::isProfileKeyAbsolutePreferred({}, scarlettKey));

        expect(Core::shouldCaptureLiveSetupAsProfile(input));

        input.userInitiated = false;
        expect(! Core::shouldCaptureLiveSetupAsProfile(input));

        input.liveKey = scarlettKey;
        input.liveKeyIsAbsolutePreferred = true;
        expect(Core::shouldCaptureLiveSetupAsProfile(input));
    }
};

static AudioDeviceProfilesHotPlugTests audioDeviceProfilesHotPlugTests;
