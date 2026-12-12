#pragma once

#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_data_structures/juce_data_structures.h>

#include "Core/MIDI/MidiDevicePresence.h"
#include "Core/MIDI/MidiManager.h"
#include "Core/MIDI/MidiPortStateCoherence.h"

namespace Core
{
    [[nodiscard]] inline juce::String midiInputDisplayNameForId(const juce::String& deviceId)
    {
        const auto devices = juce::MidiInput::getAvailableDevices();
        const int index = indexOfMidiDeviceIdentifier(devices, deviceId);
        return index >= 0 ? devices.getReference(index).name : juce::String();
    }

    [[nodiscard]] inline juce::String midiOutputDisplayNameForId(const juce::String& deviceId)
    {
        const auto devices = juce::MidiOutput::getAvailableDevices();
        const int index = indexOfMidiDeviceIdentifier(devices, deviceId);
        return index >= 0 ? devices.getReference(index).name : juce::String();
    }

    inline void maybeBackfillPortLabel(juce::ValueTree& state,
                                       const juce::Identifier& labelProperty,
                                       const juce::String& openDeviceId,
                                       const juce::String& displayName)
    {
        if (openDeviceId.isEmpty() || displayName.isEmpty())
            return;

        if (state.getProperty(labelProperty).toString().isNotEmpty())
            return;

        state.setProperty(labelProperty, displayName, nullptr);
    }

    /** True when the open handle id still appears verbatim in the OS list (not only token match). */
    [[nodiscard]] inline bool isExactMidiIdentifierLive(
        const juce::Array<juce::MidiDeviceInfo>& devices,
        const juce::String& deviceId) noexcept
    {
        if (deviceId.isEmpty())
            return false;

        for (const auto& device : devices)
            if (device.identifier == deviceId)
                return true;

        return false;
    }

    /**
     * If the remembered id resolves to a current device, reopen when missing or stale.
     * IAC / Virtual MIDI can keep a non-null handle after deviceUID changes; endpoint-token
     * equality alone must not skip close+open.
     */
    inline void refreshRememberedMidiInput(MidiManager& midiManager, const juce::String& desiredId)
    {
        if (desiredId.isEmpty())
            return;

        const auto devices = juce::MidiInput::getAvailableDevices();
        const bool available = indexOfMidiDeviceIdentifier(devices, desiredId) >= 0;
        if (! available)
        {
            if (midiManager.isInputPortOpenWithDevice(desiredId))
                midiManager.forceReopenInputPort({}, false);
            return;
        }

        const auto openId = midiManager.getOpenInputDeviceId();
        const bool openAndFresh = midiManager.isInputPortOpenWithDevice(desiredId)
                                  && isExactMidiIdentifierLive(devices, openId);
        if (! openAndFresh)
            midiManager.forceReopenInputPort(desiredId, false);
    }

    inline void refreshRememberedMidiOutput(MidiManager& midiManager, const juce::String& desiredId)
    {
        if (desiredId.isEmpty())
            return;

        const auto devices = juce::MidiOutput::getAvailableDevices();
        const bool available = indexOfMidiDeviceIdentifier(devices, desiredId) >= 0;
        if (! available)
        {
            if (midiManager.isOutputPortOpenWithDevice(desiredId))
                midiManager.forceReopenOutputPort({}, false);
            return;
        }

        const auto openId = midiManager.getOpenOutputDeviceId();
        const bool openAndFresh = midiManager.isOutputPortOpenWithDevice(desiredId)
                                  && isExactMidiIdentifierLive(devices, openId);
        if (! openAndFresh)
            midiManager.forceReopenOutputPort(desiredId, false);
    }
}
