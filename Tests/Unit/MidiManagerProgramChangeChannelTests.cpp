#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_core/juce_core.h>

#include "Core/MIDI/MidiActivityTracker.h"
#include "Core/MIDI/MidiManager.h"
#include "Core/MIDI/Queue/MidiOutboundQueue.h"
#include "MidiManagerTestSupport.h"
#include "Shared/Definitions/MatrixDeviceTypes.h"
#include "Shared/Definitions/PluginDescriptors.h"
#include "Shared/Definitions/PluginIDs.h"

using MidiManagerTestSupport::MinimalAudioProcessor;

namespace
{
    class MidiChannelAudioProcessor : public juce::AudioProcessor
    {
    public:
        explicit MidiChannelAudioProcessor(int channelChoiceIndex)
            : juce::AudioProcessor(BusesProperties())
            , apvts(*this, nullptr, "P", makeLayout(channelChoiceIndex))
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

    private:
        static juce::AudioProcessorValueTreeState::ParameterLayout makeLayout(int channelChoiceIndex)
        {
            juce::AudioProcessorValueTreeState::ParameterLayout layout;

            for (const auto& d : PluginDescriptors::MasterEditSection::MidiModule::kChoiceParameters)
            {
                if (d.parameterId
                    != PluginIDs::MasterEditSection::MidiModule::ParameterWidgets::kChannel)
                    continue;

                layout.add(std::make_unique<juce::AudioParameterChoice>(
                    juce::ParameterID(d.parameterId, 1),
                    d.hostName,
                    d.choices,
                    channelChoiceIndex));
            }

            return layout;
        }
    };

    void unlockEditorOutbound(juce::AudioProcessorValueTreeState& apvts)
    {
        apvts.state.setProperty("deviceDetected", true, nullptr);
        apvts.state.setProperty(MatrixDeviceTypes::kApvtsPropertyName,
                                MatrixDeviceTypes::kMatrix1000Id,
                                nullptr);
    }

    int queuedProgramChangeChannel(Core::MidiOutboundQueue& queue)
    {
        auto queued = queue.tryDequeueRealtime();
        if (! queued.has_value() || ! queued->isProgramChange())
            return 0;

        return queued->getChannel();
    }
}

class MidiManagerProgramChangeChannelTests : public juce::UnitTest
{
public:
    MidiManagerProgramChangeChannelTests()
        : juce::UnitTest("MidiManager Program Change Channel Tests")
    {
    }

    void runTest() override
    {
        testMissingChannelParameterUsesChannel1();
        testOmniUsesChannel1();
        testBasicChannel5UsesChannel5();
        testMonoGroup3UsesBasicChannel3();
    }

private:
    void expectProgramChangeChannel(juce::AudioProcessorValueTreeState& apvts,
                                    int expectedChannel,
                                    const juce::String& message)
    {
        Core::MidiOutboundQueue queue;
        Core::MidiActivityTracker tracker;
        MidiManager manager(apvts, queue, tracker);

        unlockEditorOutbound(apvts);
        manager.sendProgramChange(7);

        expectEquals(queuedProgramChangeChannel(queue), expectedChannel, message);
    }

    void testMissingChannelParameterUsesChannel1()
    {
        beginTest("Program Change uses channel 1 when CHANNEL parameter is absent");

        MinimalAudioProcessor proc;
        expectProgramChangeChannel(proc.apvts, 1, "Missing midiChannel falls back to channel 1");
    }

    void testOmniUsesChannel1()
    {
        beginTest("Program Change uses channel 1 when CHANNEL is OMNI");

        MidiChannelAudioProcessor proc(0);
        expectProgramChangeChannel(proc.apvts, 1, "OMNI Program Change must stay on channel 1");
    }

    void testBasicChannel5UsesChannel5()
    {
        beginTest("Program Change follows CHANNEL 5");

        MidiChannelAudioProcessor proc(5);
        expectProgramChangeChannel(proc.apvts, 5, "CHANNEL 5 Program Change must use channel 5");
    }

    void testMonoGroup3UsesBasicChannel3()
    {
        beginTest("Program Change follows MONO G3 basic channel");

        MidiChannelAudioProcessor proc(19);
        expectProgramChangeChannel(proc.apvts, 3, "MONO G3 Program Change must use channel 3");
    }
};

static MidiManagerProgramChangeChannelTests midiManagerProgramChangeChannelTests;
