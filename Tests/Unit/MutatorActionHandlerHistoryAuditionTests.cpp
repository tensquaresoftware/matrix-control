#include <functional>

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_core/juce_core.h>

#include "Core/Actions/MutatorActionHandler.h"
#include "Core/Factories/ApvtsFactory.h"
#include "Core/Services/PatchMutator/PatchMutatorEngine.h"
#include "Shared/Definitions/PluginIDs.h"

namespace PatchMutator = PluginIDs::PatchManagerSection::PatchMutatorModule::StandaloneWidgets;

namespace
{
    class TestAudioProcessor : public juce::AudioProcessor
    {
    public:
        TestAudioProcessor()
            : juce::AudioProcessor(BusesProperties())
            , apvts(*this, nullptr, "P", ApvtsFactory::createParameterLayout())
        {
        }

        juce::AudioProcessorValueTreeState apvts;

        const juce::String getName() const override { return "Test"; }
        void prepareToPlay(double, int) override {}
        void releaseResources() override {}
        void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
        juce::AudioProcessorEditor* createEditor() override { return nullptr; }
        bool hasEditor() const override { return false; }
        bool acceptsMidi() const override { return false; }
        bool producesMidi() const override { return false; }
        bool isMidiEffect() const override { return false; }
        double getTailLengthSeconds() const override { return 0.0; }
        int getNumPrograms() override { return 1; }
        int getCurrentProgram() override { return 0; }
        void setCurrentProgram(int) override {}
        const juce::String getProgramName(int) override { return {}; }
        void changeProgramName(int, const juce::String&) override {}
        void getStateInformation(juce::MemoryBlock&) override {}
        void setStateInformation(const void*, int) override {}
    };

    class RecordingEngine final : public Core::PatchMutatorEnginePort
    {
    public:
        int mutateCallCount = 0;
        int retryCallCount = 0;
        int compareCallCount = 0;
        int auditionCallCount = 0;
        int auditionCountAtLastMutate = -1;
        int auditionCountAtLastRetry = -1;

        Core::MutatorActionResult mutateResult;
        Core::MutatorActionResult retryResult;
        Core::MutatorActionResult compareResult;

        Core::MutatorActionResult mutate() override
        {
            auditionCountAtLastMutate = auditionCallCount;
            ++mutateCallCount;
            return mutateResult;
        }

        Core::MutatorActionResult retry() override
        {
            auditionCountAtLastRetry = auditionCallCount;
            ++retryCallCount;
            return retryResult;
        }

        Core::MutatorActionResult toggleCompare() override
        {
            ++compareCallCount;
            return compareResult;
        }

        Core::MutatorActionResult deleteSelected() override { return {}; }
        Core::MutatorActionResult clearHistory() override { return {}; }
        Core::MutatorActionResult exportHistory(const juce::File&) override { return {}; }
        Core::MutatorActionResult exportHistoryResolved(const juce::File&,
                                                        Core::ExportCollisionResolution) override
        {
            return {};
        }

        Core::MutatorActionResult defragHistory() override { return {}; }

        void auditionSelectedHistoryEntry() override { ++auditionCallCount; }
        void rebuildHistoryListMirrors() override {}
        void advanceHistorySelection(bool) override {}
    };

    struct Harness
    {
        TestAudioProcessor proc;
        RecordingEngine engine;
        Core::MutatorActionHandler handler;

        explicit Harness(int debounceMs)
            : handler({ proc.apvts,
                        &engine,
                        {},
                        {},
                        {},
                        {},
                        {},
                        debounceMs })
        {
        }
    };
}

class MutatorActionHandlerHistoryAuditionTests : public juce::UnitTest
{
public:
    MutatorActionHandlerHistoryAuditionTests()
        : juce::UnitTest("MutatorActionHandlerHistoryAudition")
    {
    }

    void runTest() override
    {
        mutate_flushesPendingHistoryAudition();
        retry_flushesPendingHistoryAudition();
        compare_cancelsPendingHistoryAudition();
    }

private:
    static constexpr int kTestDebounceMs = 20;

    void mutate_flushesPendingHistoryAudition()
    {
        beginTest("mutate_flushesPendingHistoryAudition");

        Harness harness(kTestDebounceMs);
        harness.engine.mutateResult.success = true;

        harness.handler.onHistorySelectionChanged();
        expectEquals(harness.engine.auditionCallCount, 0);

        harness.handler.handleAction(PatchMutator::kMutate, juce::int64(1));

        expectEquals(harness.engine.mutateCallCount, 1);
        expectEquals(harness.engine.auditionCallCount, 1);
        expectEquals(harness.engine.auditionCountAtLastMutate, 1);
    }

    void retry_flushesPendingHistoryAudition()
    {
        beginTest("retry_flushesPendingHistoryAudition");

        Harness harness(kTestDebounceMs);
        harness.engine.retryResult.success = true;

        harness.handler.onHistorySelectionChanged();
        expectEquals(harness.engine.auditionCallCount, 0);

        harness.handler.handleAction(PatchMutator::kRetry, juce::int64(1));

        expectEquals(harness.engine.retryCallCount, 1);
        expectEquals(harness.engine.auditionCallCount, 1);
        expectEquals(harness.engine.auditionCountAtLastRetry, 1);
    }

    void compare_cancelsPendingHistoryAudition()
    {
        beginTest("compare_cancelsPendingHistoryAudition");

        Harness harness(kTestDebounceMs);
        harness.engine.compareResult.success = true;

        harness.handler.onHistorySelectionChanged();
        expectEquals(harness.engine.auditionCallCount, 0);

        harness.handler.handleAction(PatchMutator::kCompare, juce::int64(1));

        expectEquals(harness.engine.compareCallCount, 1);
        expectEquals(harness.engine.auditionCallCount, 0);

        harness.handler.flushHistorySelectionDebouncerForTests();
        expectEquals(harness.engine.auditionCallCount, 0);
    }
};

static MutatorActionHandlerHistoryAuditionTests mutatorActionHandlerHistoryAuditionTests;
