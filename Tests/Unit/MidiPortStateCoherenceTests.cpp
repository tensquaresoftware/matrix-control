#include <juce_core/juce_core.h>
#include <juce_data_structures/juce_data_structures.h>

#include "Core/MIDI/MidiPortRememberedSelection.h"
#include "Core/MIDI/MidiPortStateCoherence.h"
#include "Core/MIDI/Queue/MidiRequestTiming.h"
#include "Core/MIDI/Queue/SysExDelayProfile.h"
#include "Core/PluginProcessorInternal.h"
#include "Shared/Definitions/PluginDisplayNames.h"

class MidiPortStateCoherenceTests : public juce::UnitTest
{
public:
    MidiPortStateCoherenceTests() : juce::UnitTest("MidiPortStateCoherence") {}

    void runTest() override
    {
        testCoherentPortIdAfterOpenAttempt();
        testIsMidiFromKeyboardFromConflict();
        testFooterConstants();
        testClearMidiFromKeyboardFromConflictFooterIfPresent();
        testMaybeAlignApvtsPortIdAfterOpenAttempt();
        testConflictRejectLeavesPeerRoleUnchanged();
        testSoftDeadPortUiRefreshPolicy();
        testMidiDeviceIdForUniqueDisplayLabel();
        testMaybeBackfillPortLabel();
        testSanitizePersistedMidiKeepsOfflineIds();
    }

private:
    void testCoherentPortIdAfterOpenAttempt()
    {
        beginTest("coherentPortIdAfterOpenAttempt — success prefers live open id");
        expectEquals(Core::coherentPortIdAfterOpenAttempt(true, "port-a", "port-b"),
                     juce::String("port-b"));
        expectEquals(Core::coherentPortIdAfterOpenAttempt(true, "port-a", juce::String()),
                     juce::String("port-a"));

        beginTest("coherentPortIdAfterOpenAttempt — failure mirrors open reality");
        expectEquals(Core::coherentPortIdAfterOpenAttempt(false, "port-a", juce::String()),
                     juce::String());
        expectEquals(Core::coherentPortIdAfterOpenAttempt(false, "port-a", "port-open"),
                     juce::String("port-open"));
    }

    void testIsMidiFromKeyboardFromConflict()
    {
        beginTest("isMidiFromKeyboardFromConflict — same endpoint tokens conflict");
        expect(Core::isMidiFromKeyboardFromConflict("dev-1", "dev-1"));
        expect(Core::isMidiFromKeyboardFromConflict("111 -1490109828", "222 -1490109828"));
        expect(! Core::isMidiFromKeyboardFromConflict("dev-1", "dev-2"));
        expect(! Core::isMidiFromKeyboardFromConflict({}, "dev-1"));
        expect(! Core::isMidiFromKeyboardFromConflict("dev-1", {}));
        expect(! Core::isMidiFromKeyboardFromConflict({}, {}));
    }

    void testFooterConstants()
    {
        beginTest("footer constants — Unknown and conflict copy are distinct");
        expect(juce::String(PluginDisplayNames::FooterPanel::kUnsupportedMatrixDeviceFooter)
               != juce::String(PluginDisplayNames::FooterPanel::kDeviceLockGuidance));
        expect(PluginDisplayNames::FooterPanel::kMidiFromKeyboardFromConflictFooter != nullptr);
    }

    void testClearMidiFromKeyboardFromConflictFooterIfPresent()
    {
        beginTest("clearMidiFromKeyboardFromConflictFooterIfPresent — exact-string clear only");

        juce::ValueTree state("P");
        state.setProperty("uiMessageText",
                          PluginDisplayNames::FooterPanel::kMidiFromKeyboardFromConflictFooter,
                          nullptr);
        state.setProperty("uiMessageSeverity", "warning", nullptr);
        Core::clearMidiFromKeyboardFromConflictFooterIfPresent(state);
        expect(state.getProperty("uiMessageText").toString().isEmpty());
        expect(state.getProperty("uiMessageSeverity").toString().isEmpty());

        state.setProperty("uiMessageText",
                          PluginDisplayNames::FooterPanel::kDeviceLockGuidance,
                          nullptr);
        state.setProperty("uiMessageSeverity", "error", nullptr);
        Core::clearMidiFromKeyboardFromConflictFooterIfPresent(state);
        expectEquals(state.getProperty("uiMessageText").toString(),
                     juce::String(PluginDisplayNames::FooterPanel::kDeviceLockGuidance));
    }

    void testMaybeAlignApvtsPortIdAfterOpenAttempt()
    {
        beginTest("maybeAlignApvtsPortIdAfterOpenAttempt — option 2 soft keeps desired id");
        {
            juce::ValueTree state("P");
            state.setProperty("midiInputPortId", "desired-dead", nullptr);
            Core::maybeAlignApvtsPortIdAfterOpenAttempt(
                state, "midiInputPortId", false, false, "desired-dead", {});
            expectEquals(state.getProperty("midiInputPortId").toString(), juce::String("desired-dead"));
        }

        beginTest("maybeAlignApvtsPortIdAfterOpenAttempt — reporting sync clears to open reality");
        {
            juce::ValueTree state("P");
            state.setProperty("midiInputPortId", "desired-dead", nullptr);
            Core::maybeAlignApvtsPortIdAfterOpenAttempt(
                state, "midiInputPortId", true, false, "desired-dead", {});
            expect(state.getProperty("midiInputPortId").toString().isEmpty());
        }
    }

    void testConflictRejectLeavesPeerRoleUnchanged()
    {
        beginTest("conflict reject leaves peer role unchanged — setter contract");

        // Mirrors PluginProcessor::setMidiInputPort / setKeyboardFromPort: on conflict return
        // false without writing the rejected role's port id.
        juce::ValueTree state("P");
        state.setProperty("midiInputPortId", "dev-a", nullptr);
        state.setProperty("keyboardFromPortId", "dev-b", nullptr);

        const juce::String attemptedKeyboard = "dev-a";
        expect(Core::isMidiFromKeyboardFromConflict(
            state.getProperty("midiInputPortId").toString(), attemptedKeyboard));

        // Rejected role unchanged:
        expectEquals(state.getProperty("keyboardFromPortId").toString(), juce::String("dev-b"));
        expectEquals(state.getProperty("midiInputPortId").toString(), juce::String("dev-a"));

        state.setProperty("uiMessageText",
                          PluginDisplayNames::FooterPanel::kMidiFromKeyboardFromConflictFooter,
                          nullptr);
        state.setProperty("uiMessageSeverity", "warning", nullptr);

        // Successful later selection clears conflict footer:
        state.setProperty("keyboardFromPortId", "dev-c", nullptr);
        Core::clearMidiFromKeyboardFromConflictFooterIfPresent(state);
        expect(state.getProperty("uiMessageText").toString().isEmpty());
    }

    void testSoftDeadPortUiRefreshPolicy()
    {
        beginTest("shouldForceReopenForUiRefresh — only when desired and not live");
        expect(Core::shouldForceReopenForUiRefresh("port-a", false));
        expect(! Core::shouldForceReopenForUiRefresh("port-a", true));
        expect(! Core::shouldForceReopenForUiRefresh({}, false));

        beginTest("shouldForceReopenAfterMidiDeviceListChange — any non-empty desired id");
        expect(Core::shouldForceReopenAfterMidiDeviceListChange("port-a"));
        expect(! Core::shouldForceReopenAfterMidiDeviceListChange({}));

        beginTest("shouldClearDeadPortAfterReopen — never auto-clear (power-cycle keep)");
        expect(! Core::shouldClearDeadPortAfterReopen("port-a", false));
        expect(! Core::shouldClearDeadPortAfterReopen("port-a", true));
        expect(! Core::shouldClearDeadPortAfterReopen({}, false));

        beginTest("shouldCommitPortComboSelection — keep memory on offline sentinel fallback");
        expect(Core::shouldCommitPortComboSelection("port-a", "port-b", false));
        expect(Core::shouldCommitPortComboSelection("port-a", {}, true));
        expect(! Core::shouldCommitPortComboSelection("port-a", {}, false));
        expect(Core::shouldCommitPortComboSelection({}, {}, false));

        beginTest("midiIdentifiersLikelySameEndpoint — IAC deviceUID prefix can change");
        expect(Core::midiIdentifiersLikelySameEndpoint("329597328 -1490109828",
                                                       "111111111 -1490109828"));
        expect(Core::midiIdentifiersLikelySameEndpoint("329597328 -1490109828",
                                                       "329597328 -1490109828"));
        expect(! Core::midiIdentifiersLikelySameEndpoint("329597328 -1490109828",
                                                         "329597328 865434038"));
        expect(! Core::midiIdentifiersLikelySameEndpoint({}, "329597328 -1490109828"));

        beginTest("isExactMidiIdentifierLive — stale deviceUID must not count as fresh");
        {
            juce::Array<juce::MidiDeviceInfo> devices;
            devices.add({ "Port 2", "999 -1490109828" });
            expect(Core::isExactMidiIdentifierLive(devices, "999 -1490109828"));
            expect(! Core::isExactMidiIdentifierLive(devices, "111 -1490109828"));
            expect(! Core::isExactMidiIdentifierLive(devices, {}));
        }
    }

    void testMidiDeviceIdForUniqueDisplayLabel()
    {
        beginTest("midiDeviceIdForUniqueDisplayLabel — unique name resolves");
        {
            juce::Array<juce::MidiDeviceInfo> devices;
            devices.add({ "Port 2", "id-a" });
            devices.add({ "Port 3", "id-b" });
            expectEquals(Core::midiDeviceIdForUniqueDisplayLabel(devices, "Port 2"),
                         juce::String("id-a"));
            expectEquals(Core::midiDeviceIdForUniqueDisplayLabel(devices, "port 3"),
                         juce::String("id-b"));
        }

        beginTest("midiDeviceIdForUniqueDisplayLabel — duplicate names return empty");
        {
            juce::Array<juce::MidiDeviceInfo> devices;
            devices.add({ "IAC Driver", "id-a" });
            devices.add({ "iac driver", "id-b" });
            expect(Core::midiDeviceIdForUniqueDisplayLabel(devices, "IAC Driver").isEmpty());
        }

        beginTest("midiDeviceIdForUniqueDisplayLabel — empty label or missing name");
        {
            juce::Array<juce::MidiDeviceInfo> devices;
            devices.add({ "Port 2", "id-a" });
            expect(Core::midiDeviceIdForUniqueDisplayLabel(devices, {}).isEmpty());
            expect(Core::midiDeviceIdForUniqueDisplayLabel(devices, "Missing").isEmpty());
        }
    }

    void testMaybeBackfillPortLabel()
    {
        beginTest("maybeBackfillPortLabel — writes only when empty");
        {
            juce::ValueTree state("P");
            Core::maybeBackfillPortLabel(state, "midiInputPortLabel", "id-a", "Port 2");
            expectEquals(state.getProperty("midiInputPortLabel").toString(), juce::String("Port 2"));

            Core::maybeBackfillPortLabel(state, "midiInputPortLabel", "id-a", "Other");
            expectEquals(state.getProperty("midiInputPortLabel").toString(), juce::String("Port 2"));
        }

        beginTest("maybeBackfillPortLabel — skips empty id or name");
        {
            juce::ValueTree state("P");
            Core::maybeBackfillPortLabel(state, "midiInputPortLabel", {}, "Port 2");
            expect(state.getProperty("midiInputPortLabel").toString().isEmpty());
            Core::maybeBackfillPortLabel(state, "midiInputPortLabel", "id-a", {});
            expect(state.getProperty("midiInputPortLabel").toString().isEmpty());
        }
    }

    void testSanitizePersistedMidiKeepsOfflineIds()
    {
        beginTest("sanitizePersistedMidi*PortId — trim only; keep offline ids");
        expectEquals(PluginProcessorInternal::sanitizePersistedMidiInputPortId("  keep-me  "),
                     juce::String("keep-me"));
        expectEquals(PluginProcessorInternal::sanitizePersistedMidiOutputPortId("  keep-out  "),
                     juce::String("keep-out"));
        expect(PluginProcessorInternal::sanitizePersistedMidiInputPortId({}).isEmpty());
        expectEquals(PluginProcessorInternal::sanitizePersistedMidiInputPortId("offline-not-in-os"),
                     juce::String("offline-not-in-os"));
    }
};

static MidiPortStateCoherenceTests midiPortStateCoherenceTests;

class MidiRequestTimingTests : public juce::UnitTest
{
public:
    MidiRequestTimingTests() : juce::UnitTest("MidiRequestTiming") {}

    void runTest() override
    {
        beginTest("deviceSettleMs — floors at 50 ms and scales with profile delay");
        expectEquals(Core::MidiRequestTiming::deviceSettleMs(10), 50);
        expectEquals(Core::MidiRequestTiming::deviceSettleMs(20), 100);

        beginTest("outboundIdleTimeoutMs — floors at 500 ms and scales with profile delay");
        expectEquals(Core::MidiRequestTiming::outboundIdleTimeoutMs(10), 500);
        expectEquals(Core::MidiRequestTiming::outboundIdleTimeoutMs(20), 1000);

        beginTest("profile helpers — stock M-1000 keeps historical floors");
        const auto stock = Core::SysExDelayProfile::stockDefault();
        expectEquals(Core::MidiRequestTiming::deviceSettleMs(stock),
                     Core::MidiRequestTiming::kMinDeviceSettleMs);
        expectEquals(Core::MidiRequestTiming::outboundIdleTimeoutMs(stock),
                     Core::MidiRequestTiming::kMinOutboundIdleTimeoutMs);

        beginTest("presence constants — undetected 1 s; EVERY 5/15/30 S mapped values");
        expectEquals(Core::MidiRequestTiming::kDevicePresenceRetryUndetectedMs, 1000);
        expectEquals(Core::MidiRequestTiming::kDevicePresenceHeartbeatDetectedMs, 5000);
        expectEquals(Core::MidiRequestTiming::kDevicePresenceHeartbeatEvery15sMs, 15000);
        expectEquals(Core::MidiRequestTiming::kDevicePresenceHeartbeatEvery30sMs, 30000);
    }
};

static MidiRequestTimingTests midiRequestTimingTests;
