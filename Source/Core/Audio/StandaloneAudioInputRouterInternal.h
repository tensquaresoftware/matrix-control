#pragma once

#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_core/juce_core.h>

namespace juce
{
    class StandalonePluginHolder;
}

/** Standalone-target helpers shared between the router TUs (never linked into plugin stubs). */
namespace Core::StandaloneAudioInputRouterDetail
{
    /** Device names for the current driver type only (rescans; empty when type unknown). */
    juce::StringArray collectAvailableDeviceNames(juce::AudioDeviceManager& deviceManager,
                                                  bool wantInputDevices);
    void persistHolderAudioSetup(juce::StandalonePluginHolder& holder);
    /** True once first-run Criterion C forced None in this process (auto-restore stays off). */
    bool didApplySceneAudioSafetyDefaultsThisSession();
}
