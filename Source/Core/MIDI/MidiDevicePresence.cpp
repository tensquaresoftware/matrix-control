#include "Core/MIDI/MidiDevicePresence.h"
#include "Core/MIDI/MidiDevicePresenceMatch.h"

#if JUCE_MAC || JUCE_IOS

#include <CoreMIDI/CoreMIDI.h>

namespace Core
{
    namespace
    {
        bool midiObjectReportsOffline(MIDIObjectRef object) noexcept
        {
            if (object == 0)
                return false;

            SInt32 offline = 0;
            if (MIDIObjectGetIntegerProperty(object, kMIDIPropertyOffline, &offline) != noErr)
                return false;

            return offline != 0;
        }

        bool endpointTreeIsOffline(MIDIEndpointRef endpoint) noexcept
        {
            if (endpoint == 0)
                return true;

            if (midiObjectReportsOffline(endpoint))
                return true;

            MIDIEntityRef entity = 0;
            if (MIDIEndpointGetEntity(endpoint, &entity) == noErr && entity != 0)
            {
                if (midiObjectReportsOffline(entity))
                    return true;

                MIDIDeviceRef device = 0;
                if (MIDIEntityGetDevice(entity, &device) == noErr && device != 0
                    && midiObjectReportsOffline(device))
                {
                    return true;
                }
            }

            return false;
        }

        void appendUniqueIdToken(juce::StringArray& tokens, MIDIObjectRef object)
        {
            if (object == 0)
                return;

            SInt32 objectId = 0;
            if (MIDIObjectGetIntegerProperty(object, kMIDIPropertyUniqueID, &objectId) == noErr)
                tokens.addIfNotAlreadyThere(juce::String(objectId));
        }

        void appendLiveDeviceIdForEndpoint(juce::StringArray& deviceIds, MIDIEndpointRef endpoint)
        {
            MIDIEntityRef entity = 0;
            if (MIDIEndpointGetEntity(endpoint, &entity) != noErr || entity == 0)
                return;

            MIDIDeviceRef device = 0;
            if (MIDIEntityGetDevice(entity, &device) == noErr && device != 0)
                appendUniqueIdToken(deviceIds, device);
        }

        bool isEndpointObjectType(MIDIObjectType type) noexcept
        {
            return type == kMIDIObjectType_ExternalSource
                || type == kMIDIObjectType_ExternalDestination
                || type == kMIDIObjectType_Source
                || type == kMIDIObjectType_Destination;
        }

        bool isDeviceObjectType(MIDIObjectType type) noexcept
        {
            return type == kMIDIObjectType_ExternalDevice
                || type == kMIDIObjectType_Device;
        }

        void appendResolvedConnectionObject(LiveMidiIdSets& ids,
                                            MIDIObjectRef connObject,
                                            MIDIObjectType connObjectType)
        {
            appendUniqueIdToken(ids.endpointIds, connObject);

            if (isEndpointObjectType(connObjectType))
            {
                const auto connectedEndpoint = static_cast<MIDIEndpointRef>(connObject);

                MIDIEntityRef entity = 0;
                if (MIDIEndpointGetEntity(connectedEndpoint, &entity) == noErr && entity != 0)
                    appendUniqueIdToken(ids.endpointIds, entity);

                appendLiveDeviceIdForEndpoint(ids.deviceIdsWithLiveEndpoint, connectedEndpoint);
                return;
            }

            if (isDeviceObjectType(connObjectType))
                appendUniqueIdToken(ids.deviceIdsWithLiveEndpoint, connObject);
        }

        void appendOneConnectionUniqueId(LiveMidiIdSets& ids, MIDIUniqueID connectionId)
        {
            ids.endpointIds.addIfNotAlreadyThere(juce::String(static_cast<int>(connectionId)));

            MIDIObjectRef connObject = 0;
            MIDIObjectType connObjectType = kMIDIObjectType_Other;
            if (MIDIObjectFindByUniqueID(connectionId, &connObject, &connObjectType) != noErr
                || connObject == 0)
            {
                return;
            }

            appendResolvedConnectionObject(ids, connObject, connObjectType);
        }

        /** Mirror JUCE getConnectedEndpointInfo: AMS/external cabling rewrites MidiDeviceInfo
            identifiers to connection UniqueIDs. Collect those IDs from live driver endpoints
            so filterLiveMidi* keeps the JUCE-enumerated port visible. */
        void appendConnectedExternalIds(LiveMidiIdSets& ids, MIDIEndpointRef endpoint)
        {
            CFDataRef connections = nullptr;
            if (MIDIObjectGetDataProperty(endpoint, kMIDIPropertyConnectionUniqueID, &connections) != noErr
                || connections == nullptr)
            {
                return;
            }

            const auto numConnections = static_cast<int>(CFDataGetLength(connections))
                                        / static_cast<int>(sizeof(MIDIUniqueID));

            if (numConnections <= 0)
            {
                CFRelease(connections);
                return;
            }

            auto* pid = reinterpret_cast<const SInt32*>(CFDataGetBytePtr(connections));

            for (int i = 0; i < numConnections; ++i, ++pid)
            {
                const auto connectionId = static_cast<MIDIUniqueID>(
                    juce::ByteOrder::swapIfLittleEndian(static_cast<juce::uint32>(*pid)));
                appendOneConnectionUniqueId(ids, connectionId);
            }

            CFRelease(connections);
        }

        LiveMidiIdSets collectLiveMidiIdSets(bool isInput)
        {
            LiveMidiIdSets ids;
            const ItemCount count = isInput ? MIDIGetNumberOfSources()
                                            : MIDIGetNumberOfDestinations();

            for (ItemCount i = 0; i < count; ++i)
            {
                const MIDIEndpointRef endpoint = isInput ? MIDIGetSource(i)
                                                         : MIDIGetDestination(i);
                if (endpoint == 0 || endpointTreeIsOffline(endpoint))
                    continue;

                appendUniqueIdToken(ids.endpointIds, endpoint);
                appendLiveDeviceIdForEndpoint(ids.deviceIdsWithLiveEndpoint, endpoint);
                appendConnectedExternalIds(ids, endpoint);
            }

            return ids;
        }

        bool isMidiIdentifierLive(const juce::String& identifier, bool isInput)
        {
            return identifierMatchesLiveIds(identifier, collectLiveMidiIdSets(isInput));
        }
    }

    bool isMidiInputIdentifierLive(const juce::String& identifier)
    {
        return isMidiIdentifierLive(identifier, true);
    }

    bool isMidiOutputIdentifierLive(const juce::String& identifier)
    {
        return isMidiIdentifierLive(identifier, false);
    }

    juce::Array<juce::MidiDeviceInfo> filterLiveMidiInputs(
        const juce::Array<juce::MidiDeviceInfo>& devices)
    {
        const auto liveIds = collectLiveMidiIdSets(true);
        juce::Array<juce::MidiDeviceInfo> live;

        for (const auto& device : devices)
        {
            if (identifierMatchesLiveIds(device.identifier, liveIds))
                live.add(device);
        }

        return live;
    }

    juce::Array<juce::MidiDeviceInfo> filterLiveMidiOutputs(
        const juce::Array<juce::MidiDeviceInfo>& devices)
    {
        const auto liveIds = collectLiveMidiIdSets(false);
        juce::Array<juce::MidiDeviceInfo> live;

        for (const auto& device : devices)
        {
            if (identifierMatchesLiveIds(device.identifier, liveIds))
                live.add(device);
        }

        return live;
    }
}

#else

namespace Core
{
    // Non-Apple: no reliable offline bit without exclusive openDevice probes. Fail-open —
    // keep OS-enumerated devices and treat non-empty ids as live so we never steal or hide
    // a port the session already holds.
    bool isMidiInputIdentifierLive(const juce::String& identifier)
    {
        return identifier.isNotEmpty();
    }

    bool isMidiOutputIdentifierLive(const juce::String& identifier)
    {
        return identifier.isNotEmpty();
    }

    juce::Array<juce::MidiDeviceInfo> filterLiveMidiInputs(
        const juce::Array<juce::MidiDeviceInfo>& devices)
    {
        return devices;
    }

    juce::Array<juce::MidiDeviceInfo> filterLiveMidiOutputs(
        const juce::Array<juce::MidiDeviceInfo>& devices)
    {
        return devices;
    }
}

#endif
