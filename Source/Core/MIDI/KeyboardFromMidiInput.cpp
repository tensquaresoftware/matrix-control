#include "Core/MIDI/KeyboardFromMidiInput.h"

#include <chrono>
#include <thread>

#include "Core/MIDI/MidiPortStateCoherence.h"
#include "Core/MIDI/SysEx/SysExConstants.h"

namespace Core
{
    namespace
    {
        bool isAllowedInstrumentMessage(const juce::MidiMessage& msg) noexcept
        {
            return msg.isNoteOnOrOff() || msg.isController() || msg.isPitchWheel();
        }
    }

    KeyboardFromMidiInput::KeyboardFromMidiInput(MidiOutboundQueue& queue,
                                                 MidiActivityTracker& tracker,
                                                 ActiveNoteRegistry& activeNotes)
        : queue_(queue)
        , tracker_(tracker)
        , activeNotes_(activeNotes)
    {
    }

    KeyboardFromMidiInput::~KeyboardFromMidiInput()
    {
        closePort();
    }

    bool KeyboardFromMidiInput::setPort(const juce::String& deviceId)
    {
        closePort();

        if (deviceId.isEmpty())
            return true;

        const auto devices = juce::MidiInput::getAvailableDevices();
        const int matchIndex = indexOfMidiDeviceIdentifier(devices, deviceId);
        if (matchIndex < 0)
            return false;

        const auto& match = devices.getReference(matchIndex);
        midiInput_ = juce::MidiInput::openDevice(match.identifier, this);
        if (midiInput_ == nullptr)
            return false;

        midiInput_->start();
        openDeviceId_ = match.identifier;
        return true;
    }

    void KeyboardFromMidiInput::closePort()
    {
        if (midiInput_ != nullptr)
        {
            midiInput_->stop();
            std::this_thread::sleep_for(
                std::chrono::milliseconds(SysExConstants::kMidiInputStopDelayMs));
            midiInput_.reset();
        }
        openDeviceId_.clear();
    }

    bool KeyboardFromMidiInput::isPortOpen() const noexcept
    {
        return midiInput_ != nullptr;
    }

    juce::String KeyboardFromMidiInput::getOpenDeviceId() const noexcept
    {
        return openDeviceId_;
    }

    void KeyboardFromMidiInput::processIncomingMessage(const juce::MidiMessage& message)
    {
        if (isAllowedInstrumentMessage(message))
        {
            activeNotes_.apply(message);
            queue_.enqueueRealtime(message);
            tracker_.notifyActivity(MidiActivityTracker::Path::kInstrument);
        }
    }

    void KeyboardFromMidiInput::handleIncomingMidiMessage(juce::MidiInput*,
                                                          const juce::MidiMessage& message)
    {
        processIncomingMessage(message);
    }
}
