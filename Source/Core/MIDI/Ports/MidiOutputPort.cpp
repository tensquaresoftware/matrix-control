#include "MidiOutputPort.h"
#include "Core/Loggers/MidiLogger.h"
#include "Core/MIDI/MidiPortStateCoherence.h"

MidiOutputPort::MidiOutputPort()
    : portIsOpen(false)
{
}

MidiOutputPort::~MidiOutputPort()
{
    closePort();
}

Core::MidiPortOpenResult MidiOutputPort::openPort(const juce::String& deviceId)
{
    Core::MidiPortOpenResult result;
    if (deviceId.isEmpty())
    {
        MidiLogger::getInstance().logWarning("MidiOutputPort::openPort: empty device ID");
        result.failureReason = Core::MidiPortOpenFailureReason::kNotFound;
        return result;
    }

    const auto devices = juce::MidiOutput::getAvailableDevices();
    if (isOpenWithDevice(deviceId) && midiOutput != nullptr)
    {
        const int openIndex = Core::indexOfMidiDeviceIdentifier(devices, openDeviceId_);
        if (openIndex >= 0)
            result.portDisplayName = devices.getReference(openIndex).name;
        return result;
    }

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
    midiOutput = juce::MidiOutput::openDevice(match.identifier);
    if (midiOutput == nullptr)
    {
        result.failureReason = Core::MidiPortOpenFailureReason::kOpenRejected;
        return result;
    }

    portIsOpen = true;
    openDeviceId_ = match.identifier;
    MidiLogger::getInstance().logInfo("MIDI output port opened: [" + match.name + "]");
    return result;
}

void MidiOutputPort::closePort()
{
    if (midiOutput != nullptr)
    {
        MidiLogger::getInstance().logInfo("MIDI output port closed");
        midiOutput.reset();
    }
    portIsOpen = false;
    openDeviceId_.clear();
}

bool MidiOutputPort::isOpenWithDevice(const juce::String& deviceId) const noexcept
{
    return portIsOpen && midiOutput != nullptr
        && Core::midiIdentifiersLikelySameEndpoint(openDeviceId_, deviceId);
}

juce::String MidiOutputPort::getOpenDeviceId() const noexcept
{
    return openDeviceId_;
}

bool MidiOutputPort::isOpen() const noexcept
{
    return portIsOpen && midiOutput != nullptr;
}

juce::MidiOutput* MidiOutputPort::getMidiOutput() const noexcept
{
    return midiOutput.get();
}
