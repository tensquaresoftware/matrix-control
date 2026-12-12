#include <thread>
#include <chrono>

#include "MidiInputPort.h"
#include "Core/Loggers/MidiLogger.h"
#include "Core/MIDI/MidiPortStateCoherence.h"

namespace
{
    Core::MidiPortOpenResult reuseOpenInputResult(
        const juce::Array<juce::MidiDeviceInfo>& devices,
        const juce::String& openDeviceId)
    {
        Core::MidiPortOpenResult result;
        const int openIndex = Core::indexOfMidiDeviceIdentifier(devices, openDeviceId);
        if (openIndex >= 0)
            result.portDisplayName = devices.getReference(openIndex).name;
        return result;
    }
}

MidiInputPort::MidiInputPort()
    : portIsOpen(false)
{
}

MidiInputPort::~MidiInputPort()
{
    closePort();
}

Core::MidiPortOpenResult MidiInputPort::openPort(const juce::String& deviceId,
                                                 juce::MidiInputCallback* callback)
{
    Core::MidiPortOpenResult result;
    if (deviceId.isEmpty())
    {
        MidiLogger::getInstance().logWarning("MidiInputPort::openPort: empty device ID");
        result.failureReason = Core::MidiPortOpenFailureReason::kNotFound;
        return result;
    }

    const auto devices = juce::MidiInput::getAvailableDevices();
    if (isOpenWithDevice(deviceId) && midiInput != nullptr)
        return reuseOpenInputResult(devices, openDeviceId_);

    closePort();

    const int matchIndex = Core::indexOfMidiDeviceIdentifier(devices, deviceId);
    if (matchIndex < 0)
    {
        result.portDisplayName = deviceId;
        result.failureReason = Core::MidiPortOpenFailureReason::kNotFound;
        return result;
    }

    const auto& match = devices.getReference(matchIndex);
    result.portDisplayName = match.name;
    midiInput = juce::MidiInput::openDevice(match.identifier, callback);
    if (midiInput == nullptr)
    {
        result.failureReason = Core::MidiPortOpenFailureReason::kOpenRejected;
        return result;
    }

    if (callback != nullptr)
        midiInput->start();

    portIsOpen = true;
    openDeviceId_ = match.identifier;
    MidiLogger::getInstance().logInfo("MIDI input opened: [" + match.name + "]");
    return result;
}

void MidiInputPort::closePort()
{
    if (midiInput != nullptr)
    {
        midiInput->stop();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
        MidiLogger::getInstance().logInfo("MIDI input port closed");
    }
    midiInput.reset();
    portIsOpen = false;
    openDeviceId_.clear();
}

bool MidiInputPort::isOpenWithDevice(const juce::String& deviceId) const noexcept
{
    return portIsOpen && midiInput != nullptr
        && Core::midiIdentifiersLikelySameEndpoint(openDeviceId_, deviceId);
}

juce::String MidiInputPort::getOpenDeviceId() const noexcept
{
    return openDeviceId_;
}

bool MidiInputPort::isOpen() const noexcept
{
    return portIsOpen && midiInput != nullptr;
}

juce::MidiInput* MidiInputPort::getMidiInput() const noexcept
{
    return midiInput.get();
}
