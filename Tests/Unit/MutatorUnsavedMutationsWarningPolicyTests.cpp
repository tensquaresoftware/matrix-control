#include <juce_core/juce_core.h>
#include <juce_data_structures/juce_data_structures.h>

#include "Core/Services/MutatorDeleteWarningPolicy.h"
#include "Core/Services/MutatorUnsavedMutationsWarningPolicy.h"
#include "Core/Services/UnsavedEditWarningPolicy.h"
#include "Shared/Definitions/PluginIDs.h"

namespace
{
    using namespace PluginIDs::Settings::UnsavedMutationsPolicy;

    enum class HistoryGateOutcome
    {
        kProceedSilently,
        kModalShown
    };

    // Mirrors PluginProcessor::confirmPatchContextChangeGate (history branch only).
    HistoryGateOutcome simulateHistoryGate(int rootCount, int policyId)
    {
        if (rootCount == 0)
            return HistoryGateOutcome::kProceedSilently;

        if (! Core::MutatorUnsavedMutationsWarning::shouldPrompt(policyId))
            return HistoryGateOutcome::kProceedSilently;

        return HistoryGateOutcome::kModalShown;
    }

    // Mirrors the gate's getProperty(..., kDefault) read.
    int readUnsavedMutationsPolicy(const juce::ValueTree& state)
    {
        return static_cast<int>(state.getProperty(
            PluginIDs::Settings::kUnsavedMutationsPolicy,
            kDefault));
    }
}

class MutatorUnsavedMutationsWarningPolicyTests : public juce::UnitTest
{
public:
    MutatorUnsavedMutationsWarningPolicyTests()
        : juce::UnitTest("MutatorUnsavedMutationsWarningPolicy")
    {
    }

    void runTest() override
    {
        testDefaultWarn_nonEmptyHistoryShowsModal();
        testNeverWarn_nonEmptyHistoryProceedsSilently();
        testEmptyHistory_neverPromptsForAnyPolicy();
        testUnknownPolicy_fallsBackToPrompt();
        testPropertyMissing_defaultsToAlwaysWarn();
        testPropertyNeverWarn_roundTripsThroughGetProperty();
        testNeverWarn_isIndependentFromOtherPolicies();
    }

private:
    void testDefaultWarn_nonEmptyHistoryShowsModal()
    {
        beginTest("UM-01 default warn - non-empty history shows modal");

        expect(kDefault == kAlwaysWarn);
        expect(Core::MutatorUnsavedMutationsWarning::shouldPrompt(kDefault));
        expect(Core::MutatorUnsavedMutationsWarning::shouldPrompt(kAlwaysWarn));
        expect(simulateHistoryGate(3, kDefault) == HistoryGateOutcome::kModalShown);
        expect(simulateHistoryGate(1, kAlwaysWarn) == HistoryGateOutcome::kModalShown);
    }

    void testNeverWarn_nonEmptyHistoryProceedsSilently()
    {
        beginTest("UM-02 never warn - non-empty history proceeds without modal");

        expect(! Core::MutatorUnsavedMutationsWarning::shouldPrompt(kNeverWarn));
        expect(simulateHistoryGate(3, kNeverWarn) == HistoryGateOutcome::kProceedSilently);
    }

    void testEmptyHistory_neverPromptsForAnyPolicy()
    {
        beginTest("UM-03 empty history - no modal regardless of policy");

        expect(simulateHistoryGate(0, kAlwaysWarn) == HistoryGateOutcome::kProceedSilently);
        expect(simulateHistoryGate(0, kNeverWarn) == HistoryGateOutcome::kProceedSilently);
        expect(simulateHistoryGate(0, kDefault) == HistoryGateOutcome::kProceedSilently);
    }

    void testUnknownPolicy_fallsBackToPrompt()
    {
        beginTest("UM-04 unknown policy value keeps the modal");

        // Garbage must not silence; missing property is covered separately via getProperty.
        expect(Core::MutatorUnsavedMutationsWarning::shouldPrompt(0));
        expect(Core::MutatorUnsavedMutationsWarning::shouldPrompt(99));
    }

    void testPropertyMissing_defaultsToAlwaysWarn()
    {
        beginTest("UM-A5 missing property - getProperty default keeps the modal");

        juce::ValueTree state("APVTS");
        const int policyId = readUnsavedMutationsPolicy(state);

        expect(policyId == kDefault);
        expect(Core::MutatorUnsavedMutationsWarning::shouldPrompt(policyId));
        expect(simulateHistoryGate(2, policyId) == HistoryGateOutcome::kModalShown);
    }

    void testPropertyNeverWarn_roundTripsThroughGetProperty()
    {
        beginTest("UM-A5 NEVER WARN - setProperty round-trip silences history gate");

        juce::ValueTree state("APVTS");
        state.setProperty(PluginIDs::Settings::kUnsavedMutationsPolicy, kNeverWarn, nullptr);

        const int policyId = readUnsavedMutationsPolicy(state);

        expect(policyId == kNeverWarn);
        expect(! Core::MutatorUnsavedMutationsWarning::shouldPrompt(policyId));
        expect(simulateHistoryGate(2, policyId) == HistoryGateOutcome::kProceedSilently);
    }

    void testNeverWarn_isIndependentFromOtherPolicies()
    {
        beginTest("UM-05 orthogonal - other warn policies are unaffected");

        juce::ValueTree state("APVTS");
        state.setProperty(PluginIDs::Settings::kUnsavedMutationsPolicy, kNeverWarn, nullptr);
        state.setProperty(PluginIDs::Settings::kDeleteWarningPolicy,
                          PluginIDs::Settings::DeleteWarningPolicy::kAlwaysWarn,
                          nullptr);
        state.setProperty(PluginIDs::Settings::kUnsavedStatePolicy,
                          PluginIDs::Settings::UnsavedStatePolicy::kAlwaysWarn,
                          nullptr);

        const int unsavedMutationsPolicy = readUnsavedMutationsPolicy(state);
        const int deleteWarningPolicy = static_cast<int>(state.getProperty(
            PluginIDs::Settings::kDeleteWarningPolicy,
            PluginIDs::Settings::DeleteWarningPolicy::kDefault));
        const int unsavedStatePolicy = static_cast<int>(state.getProperty(
            PluginIDs::Settings::kUnsavedStatePolicy,
            PluginIDs::Settings::UnsavedStatePolicy::kDefault));

        expect(! Core::MutatorUnsavedMutationsWarning::shouldPrompt(unsavedMutationsPolicy));
        expect(Core::MutatorDeleteWarning::shouldPrompt(deleteWarningPolicy));
        expect(Core::UnsavedEditWarning::shouldPrompt(unsavedStatePolicy, true));
        expect(simulateHistoryGate(3, unsavedMutationsPolicy)
               == HistoryGateOutcome::kProceedSilently);
    }
};

static MutatorUnsavedMutationsWarningPolicyTests mutatorUnsavedMutationsWarningPolicyTests;
