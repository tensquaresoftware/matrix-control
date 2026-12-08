#include <juce_core/juce_core.h>

#include "Core/MIDI/MidiDevicePresenceMatch.h"

class MidiDevicePresenceMatchTests : public juce::UnitTest
{
public:
    MidiDevicePresenceMatchTests() : juce::UnitTest("MidiDevicePresenceMatch") {}

    void runTest() override
    {
        testEmptyAndExactEndpoint();
        testSingleTokenDeviceUniqueId();
        testMultiTokenMatchesEndpointOrDevice();
        testExternalConnectionStyleIdentifiers();
    }

private:
    void testEmptyAndExactEndpoint()
    {
        beginTest("identifierMatchesLiveIds - empty id or empty live set");

        Core::LiveMidiIdSets ids;
        expect(! Core::identifierMatchesLiveIds({}, ids));
        expect(! Core::identifierMatchesLiveIds("123", ids));

        ids.endpointIds.add("123");
        expect(! Core::identifierMatchesLiveIds({}, ids));
        expect(Core::identifierMatchesLiveIds("123", ids));
    }

    void testSingleTokenDeviceUniqueId()
    {
        beginTest("identifierMatchesLiveIds - single token may match device UniqueID");

        Core::LiveMidiIdSets ids;
        ids.endpointIds.add("ep-1");
        ids.deviceIdsWithLiveEndpoint.add("dev-9");

        expect(Core::identifierMatchesLiveIds("dev-9", ids));
        expect(! Core::identifierMatchesLiveIds("missing", ids));
    }

    void testMultiTokenMatchesEndpointOrDevice()
    {
        beginTest("identifierMatchesLiveIds - multi-token matches endpoint or device part");

        Core::LiveMidiIdSets ids;
        ids.endpointIds.add("ep-1");
        ids.deviceIdsWithLiveEndpoint.add("dev-9");

        expect(Core::identifierMatchesLiveIds("ep-1, other", ids));
        expect(Core::identifierMatchesLiveIds("noise,dev-9", ids));
        expect(! Core::identifierMatchesLiveIds("a, b", ids));
    }

    void testExternalConnectionStyleIdentifiers()
    {
        beginTest("identifierMatchesLiveIds - AMS/external JUCE connection-style ids");

        // JUCE getEndpointInfo(external, true) often yields "deviceId endpointId".
        Core::LiveMidiIdSets ids;
        ids.endpointIds.add("driver-ep-1");
        ids.endpointIds.add("ext-ep-42");
        ids.deviceIdsWithLiveEndpoint.add("ext-dev-7");

        expect(Core::identifierMatchesLiveIds("ext-dev-7 ext-ep-42", ids));
        expect(Core::identifierMatchesLiveIds("ext-ep-42", ids));
        expect(Core::identifierMatchesLiveIds("noise,ext-dev-7", ids));
        expect(! Core::identifierMatchesLiveIds("offline-ext offline-ep", ids));
    }
};

static MidiDevicePresenceMatchTests midiDevicePresenceMatchTests;
