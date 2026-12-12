#pragma once

#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_core/juce_core.h>
#include <juce_data_structures/juce_data_structures.h>

#include "Shared/Definitions/PluginDisplayNames.h"

namespace Core
{
    /**
     * JUCE CoreMIDI identifiers are often "deviceUID endpointUID". Toggling IAC
     * "device is connected" can mint a new deviceUID while the endpointUID stays —
     * exact string match then fails even though it is the same Port N.
     */
    [[nodiscard]] inline juce::String midiIdentifierEndpointToken(
        const juce::String& identifier) noexcept
    {
        const auto trimmed = identifier.trim();
        const int space = trimmed.lastIndexOfChar(' ');
        return space >= 0 ? trimmed.substring(space + 1).trim() : trimmed;
    }

    [[nodiscard]] inline bool midiIdentifiersLikelySameEndpoint(
        const juce::String& left,
        const juce::String& right) noexcept
    {
        if (left.isEmpty() || right.isEmpty())
            return false;

        if (left == right)
            return true;

        const auto leftToken = midiIdentifierEndpointToken(left);
        const auto rightToken = midiIdentifierEndpointToken(right);
        return leftToken.isNotEmpty() && leftToken == rightToken;
    }

    /** Exact match first, then endpoint-UID token (IAC deviceUID prefix changes). */
    [[nodiscard]] inline int indexOfMidiDeviceIdentifier(
        const juce::Array<juce::MidiDeviceInfo>& devices,
        const juce::String& deviceId) noexcept
    {
        for (int i = 0; i < devices.size(); ++i)
            if (devices.getReference(i).identifier == deviceId)
                return i;

        for (int i = 0; i < devices.size(); ++i)
            if (midiIdentifiersLikelySameEndpoint(devices.getReference(i).identifier, deviceId))
                return i;

        return -1;
    }

    /** After a port open attempt: prefer the live open id (may differ after IAC remap). */
    inline juce::String coherentPortIdAfterOpenAttempt(bool openSucceeded,
                                                       const juce::String& requestedId,
                                                       const juce::String& currentlyOpenId) noexcept
    {
        if (openSucceeded)
            return currentlyOpenId.isNotEmpty() ? currentlyOpenId : requestedId;

        return currentlyOpenId;
    }

    /** Standalone: MIDI From and Keyboard From must not share the same input endpoint. */
    inline bool isMidiFromKeyboardFromConflict(const juce::String& midiFromId,
                                               const juce::String& keyboardFromId) noexcept
    {
        return midiFromId.isNotEmpty()
            && keyboardFromId.isNotEmpty()
            && midiIdentifiersLikelySameEndpoint(midiFromId, keyboardFromId);
    }

    /** Exact-string clear of the same-device conflict footer (leave unrelated footers alone). */
    inline void clearMidiFromKeyboardFromConflictFooterIfPresent(juce::ValueTree& state)
    {
        if (state.getProperty("uiMessageText").toString()
            != juce::String(PluginDisplayNames::FooterPanel::kMidiFromKeyboardFromConflictFooter))
        {
            return;
        }

        state.setProperty("uiMessageText", juce::String(), nullptr);
        state.setProperty("uiMessageSeverity", juce::String(), nullptr);
    }

    /** Option 2 (V1.2): when alignToOpenReality is true (final / reporting sync), write the
        coherent port id into APVTS. Soft intermediate retries pass false to keep the desired id. */
    inline void maybeAlignApvtsPortIdAfterOpenAttempt(juce::ValueTree& state,
                                                      const juce::Identifier& property,
                                                      bool alignToOpenReality,
                                                      bool openSucceeded,
                                                      const juce::String& requestedId,
                                                      const juce::String& currentlyOpenId)
    {
        if (! alignToOpenReality)
            return;

        const auto coherentId = coherentPortIdAfterOpenAttempt(openSucceeded, requestedId, currentlyOpenId);
        if (coherentId != state.getProperty(property).toString())
            state.setProperty(property, coherentId, nullptr);
    }

    /** UI soft dead-port policy: only attempt force-reopen when presence says not live. */
    [[nodiscard]] inline bool shouldForceReopenForUiRefresh(const juce::String& desiredId,
                                                            bool identifierStillLive) noexcept
    {
        return desiredId.isNotEmpty() && ! identifierStillLive;
    }

    /**
     * OS MIDI topology change (hot-plug / interface power-cycle): reopen whenever a port is
     * still desired. JUCE keeps the previous endpoint handle when the same id returns, and
     * setMidi*Port no-ops on isOpenWithDevice — only close+open revives the pipe.
     */
    [[nodiscard]] inline bool shouldForceReopenAfterMidiDeviceListChange(
        const juce::String& desiredId) noexcept
    {
        return desiredId.isNotEmpty();
    }

    /**
     * Soft UI refresh / topology revive: never wipe the remembered From/To id when reopen fails.
     * Clearing broke power-cycle auto-reconnect (combo fell back to NO INPUT / NO OUTPUT).
     * Only an explicit user choice of the none sentinel should clear APVTS.
     */
    [[nodiscard]] inline bool shouldClearDeadPortAfterReopen(const juce::String& /*desiredId*/,
                                                            bool /*reopenSucceeded*/) noexcept
    {
        return false;
    }

    /**
     * Settings MIDI combo onChange: commit empty (NO INPUT / NO OUTPUT) only when the previous
     * remembered id is still listed — that means the user picked the sentinel on purpose.
     * If the previous id vanished from the OS list, the combo only fell back to the sentinel
     * and must not erase the remembered ports.
     */
    [[nodiscard]] inline bool shouldCommitPortComboSelection(
        const juce::String& previousDesiredId,
        const juce::String& selectedId,
        bool previousIdListedInCombo) noexcept
    {
        if (selectedId.isNotEmpty())
            return true;

        if (previousDesiredId.isEmpty())
            return true;

        return previousIdListedInCombo;
    }

    /**
     * Resolve a display label to a device id only when exactly one device matches
     * (case-insensitive). Ambiguous duplicate names return empty — never first-match.
     */
    [[nodiscard]] inline juce::String midiDeviceIdForUniqueDisplayLabel(
        const juce::Array<juce::MidiDeviceInfo>& devices,
        const juce::String& label) noexcept
    {
        if (label.isEmpty())
            return {};

        juce::String found;
        for (const auto& device : devices)
        {
            if (! device.name.equalsIgnoreCase(label))
                continue;

            if (found.isNotEmpty())
                return {};

            found = device.identifier;
        }

        return found;
    }
}
