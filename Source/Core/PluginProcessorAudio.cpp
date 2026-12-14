// Extracted from PluginProcessor.cpp for modular maintenance.
// Audio passthrough, input gain, Audio From routing and hardware latency.

#include <cmath>

#include "PluginProcessor.h"
#include "PluginProcessorInternal.h"

#include "Core/Audio/AudioFromSourceSync.h"
#include "Core/Audio/AudioInputSourceCatalog.h"
#include "Core/Audio/AudioPassthroughProcessor.h"
#include "Core/Audio/DeviceAudioInputPreference.h"
#include "Core/Audio/HardwareLatency.h"
#include "Core/Audio/SceneAudioSafety.h"
#include "Core/Audio/StandaloneAudioInputRouter.h"
#include "Core/Services/DeviceTypeRegistry.h"
#include "Shared/Definitions/MatrixDeviceTypes.h"
#include "Shared/Definitions/PluginAudioConstants.h"
#include "Shared/Definitions/PluginIDs.h"

using namespace PluginProcessorInternal;

float PluginProcessor::dbToLinearGain(float gainDb) noexcept
{
    if (gainDb <= PluginAudioConstants::kSilenceInputGainDb)
        return 0.0f;

    return std::pow(10.0f, gainDb / 20.0f);
}

bool PluginProcessor::getInstrumentPathEnabled(const juce::MidiBuffer& midiMessages) const
{
    if (isStandaloneWrapper())
    {
        const auto property = apvts.state.getProperty("keyboardFromEnabled", false);
        return property.isBool() && static_cast<bool>(property);
    }

    return midiMessages.getNumEvents() > 0;
}

void PluginProcessor::ensureAudioInputBusEnabled()
{
    if (getBusCount(true) <= 0)
        return;

    enableAllBuses();
}

int PluginProcessor::getAudioFromInputChannelCount() const noexcept
{
    if (getBusCount(true) <= 0)
        return 0;

    return getChannelCountOfBus(true, 0);
}

int PluginProcessor::getMainOutputChannelCount() const noexcept
{
    if (getBusCount(false) <= 0)
        return 0;

    return getChannelCountOfBus(false, 0);
}

void PluginProcessor::refreshAudioPassthroughLayout(double sampleRate)
{
    const bool inputEnabled = getTotalNumInputChannels() > 0
                              && getAudioFromInputChannelCount() > 0;
    audioPassthroughProcessor_->prepare(getAudioFromInputChannelCount(),
                                        getMainOutputChannelCount(),
                                        inputEnabled,
                                        sampleRate);
}

void PluginProcessor::syncAudioRuntimeFromState()
{
    const auto gainDb = static_cast<float>(apvts.state.getProperty("inputGainDb", 0.0f));
    const float sanitizedDb = std::isfinite(gainDb) ? gainDb : 0.0f;
    const float snappedDb = PluginAudioConstants::snapInputGainDb(sanitizedDb);
    inputGainLinear_.store(dbToLinearGain(snappedDb), std::memory_order_relaxed);

    const auto sourceId = apvts.state.getProperty("audioFromSourceId", juce::String()).toString();

    syncAudioPassthroughFromSourceId(sourceId);
}

void PluginProcessor::syncAudioPassthroughFromSourceId(const juce::String& sourceId)
{
    const auto decision = Core::decideAudioFromSourceSync(sourceId);
    Core::applyAudioFromSourceSync(*audioPassthroughProcessor_, decision);

    if (! isStandaloneWrapper())
        return;

    // JUCE standalone defaults muteInput on (feedback protection) and shows a sticky
    // banner. Clear mute only when a real Audio From source is applied. NO INPUT must
    // not call disableInputMonitoring — that is software silence only.
    if (! decision.passthroughActive)
        return;

    runSyncOnMessageThread([]
    {
        Core::StandaloneAudioInputRouter::enableInputMonitoring();
    });
}

void PluginProcessor::setInputGainDb(float gainDb)
{
    const float snappedDb = PluginAudioConstants::snapInputGainDb(gainDb);
    inputGainLinear_.store(dbToLinearGain(snappedDb), std::memory_order_relaxed);
    apvts.state.setProperty("inputGainDb", snappedDb, nullptr);
}

void PluginProcessor::setHardwareLatencyMs(float latencyMs)
{
    const float quantizedMs = Core::HardwareLatency::quantizeMs(latencyMs);
    apvts.state.setProperty(PluginIDs::Settings::kHardwareLatencyMs, quantizedMs, nullptr);
    applyHardwareLatencyToHost();
    notifyNonParameterStateChanged();
}

float PluginProcessor::getHardwareLatencyMs() const
{
    const auto property = apvts.state.getProperty(PluginIDs::Settings::kHardwareLatencyMs, 0.0f);
    return Core::HardwareLatency::quantizeMs(static_cast<float>(property));
}

void PluginProcessor::syncHardwareLatencyFromState()
{
    const auto property = apvts.state.getProperty(PluginIDs::Settings::kHardwareLatencyMs, Core::HardwareLatency::kMinMs);
    const float quantizedMs = Core::HardwareLatency::quantizeMs(static_cast<float>(property));

    if (! juce::approximatelyEqual(static_cast<float>(property), quantizedMs))
        apvts.state.setProperty(PluginIDs::Settings::kHardwareLatencyMs, quantizedMs, nullptr);

    applyHardwareLatencyToHost();
}

void PluginProcessor::applyHardwareLatencyToHost()
{
    const double sampleRate = audioPassthroughSampleRate_ > 0.0 ? audioPassthroughSampleRate_ : 44100.0;
    const float latencyMs = getHardwareLatencyMs();
    const int latencyInSamples = Core::HardwareLatency::msToSamples(latencyMs, sampleRate);
    setLatencySamples(latencyInSamples);
    updateHostDisplay();
}

void PluginProcessor::setAudioFromChannelMode(int mode)
{
    const int clampedMode = juce::jlimit(0, 2, mode);
    audioPassthroughProcessor_->setChannelMode(static_cast<Core::AudioFromChannelMode>(clampedMode));
    apvts.state.setProperty("audioFromChannelMode", clampedMode, nullptr);
}

void PluginProcessor::setAudioFromSourceId(const juce::String& sourceId)
{
    apvts.state.setProperty("audioFromSourceId", sourceId, nullptr);

    if (sourceId.isEmpty())
        apvts.state.removeProperty(Core::kAudioFromBoundInputDeviceNameProperty, nullptr);
    else
    {
        // A new live selection replaces any stash from a previous device-absence clear.
        clearSuspendedAudioFrom();
    }

    syncAudioPassthroughFromSourceId(sourceId);

    const auto decision = Core::decideAudioFromSourceSync(sourceId);

    if (! decision.shouldWriteChannelModeProperty)
        return;

    apvts.state.setProperty("audioFromChannelMode",
                            static_cast<int>(decision.channelMode),
                            nullptr);
}

void PluginProcessor::bindAudioFromInputDeviceIdentity(const juce::String& deviceName)
{
    const auto sourceId = apvts.state.getProperty("audioFromSourceId", juce::String()).toString();

    if (sourceId.isEmpty() || deviceName.isEmpty())
    {
        apvts.state.removeProperty(Core::kAudioFromBoundInputDeviceNameProperty, nullptr);
        return;
    }

    apvts.state.setProperty(Core::kAudioFromBoundInputDeviceNameProperty, deviceName, nullptr);
}

void PluginProcessor::suspendAudioFromForDeviceAbsence()
{
    const auto sourceId = apvts.state.getProperty("audioFromSourceId", juce::String()).toString();
    const auto boundIdentity =
        apvts.state.getProperty(Core::kAudioFromBoundInputDeviceNameProperty, juce::String()).toString();

    if (Core::shouldSuspendAudioFromSelection(sourceId, boundIdentity))
    {
        apvts.state.setProperty(Core::kAudioFromSuspendedSourceIdProperty, sourceId, nullptr);
        apvts.state.setProperty(Core::kAudioFromSuspendedBoundInputDeviceNameProperty,
                                boundIdentity,
                                nullptr);
    }

    // Clear the live selection directly. Empty setAudioFromSourceId does not clear the stash
    // (intentional: absence clear must not cancel revive); only a new non-empty selection does.
    apvts.state.setProperty("audioFromSourceId", juce::String(), nullptr);
    apvts.state.removeProperty(Core::kAudioFromBoundInputDeviceNameProperty, nullptr);
    syncAudioPassthroughFromSourceId({});

    const auto decision = Core::decideAudioFromSourceSync({});
    if (decision.shouldWriteChannelModeProperty)
    {
        apvts.state.setProperty("audioFromChannelMode",
                                static_cast<int>(decision.channelMode),
                                nullptr);
    }
}

void PluginProcessor::clearSuspendedAudioFrom()
{
    apvts.state.removeProperty(Core::kAudioFromSuspendedSourceIdProperty, nullptr);
    apvts.state.removeProperty(Core::kAudioFromSuspendedBoundInputDeviceNameProperty, nullptr);
}

bool PluginProcessor::tryReviveSuspendedAudioFrom()
{
    const auto suspendedSourceId =
        apvts.state.getProperty(Core::kAudioFromSuspendedSourceIdProperty, juce::String()).toString();
    const auto suspendedBound =
        apvts.state
            .getProperty(Core::kAudioFromSuspendedBoundInputDeviceNameProperty, juce::String())
            .toString();
    const auto currentIdentity = Core::StandaloneAudioInputRouter::getCurrentInputDeviceName();
    const auto catalogIds = getAudioInputSourceIds();

    if (! Core::shouldReviveSuspendedAudioFrom(
            suspendedSourceId, suspendedBound, currentIdentity, catalogIds))
    {
        return false;
    }

    clearSuspendedAudioFrom();
    setAudioFromSourceId(suspendedSourceId);
    bindAudioFromInputDeviceIdentity(currentIdentity);
    return true;
}

juce::StringArray PluginProcessor::getAudioInputSourceNames() const
{
    juce::StringArray names;
    const auto entries = Core::AudioInputSourceCatalog::buildForProcessor(isStandaloneWrapper());

    for (const auto& entry : entries)
        names.add(entry.displayName);

    return names;
}

juce::StringArray PluginProcessor::getAudioInputSourceIds() const
{
    juce::StringArray ids;
    const auto entries = Core::AudioInputSourceCatalog::buildForProcessor(isStandaloneWrapper());

    for (const auto& entry : entries)
        ids.add(entry.sourceId);

    return ids;
}

void PluginProcessor::initializeAudioProperties()
{
    if (!apvts.state.hasProperty("inputGainDb"))
        apvts.state.setProperty("inputGainDb", 0.0f, nullptr);

    if (!apvts.state.hasProperty("audioFromChannelMode"))
        apvts.state.setProperty("audioFromChannelMode", 0, nullptr);

    if (!apvts.state.hasProperty("audioFromSourceId"))
        apvts.state.setProperty("audioFromSourceId", juce::String(), nullptr);

    const auto savedGainDb = static_cast<float>(apvts.state.getProperty("inputGainDb", 0.0f));
    setInputGainDb(savedGainDb);

    const auto savedSourceId = apvts.state.getProperty("audioFromSourceId", juce::String()).toString();
    const auto sourceIdToApply = Core::resolveAudioFromSourceIdAtInit(savedSourceId);

    // Empty id must stay empty — never invent stereo:0 / mono:* from channel mode.
    if (sourceIdToApply.isNotEmpty())
        setAudioFromSourceId(sourceIdToApply);
}

void PluginProcessor::applyPreferredStandaloneAudioFromForDeviceType()
{
    if (! isStandaloneWrapper())
        return;

    const bool deviceDetected = static_cast<bool>(apvts.state.getProperty("deviceDetected", false));
    const auto deviceType = Core::DeviceTypeRegistry::fromApvtsProperty(
        apvts.state.getProperty(MatrixDeviceTypes::kApvtsPropertyName));
    const auto kind = Core::preferredAudioFromKind(deviceType, deviceDetected);

    if (kind == Core::PreferredAudioFromKind::kNone)
        return;

    const auto currentSourceId = apvts.state.getProperty("audioFromSourceId", juce::String()).toString();

    // Empty = None (user or scene-safety clear): never silent-rearm after Input fallback.
    if (! Core::shouldApplyPreferredAudioFrom(currentSourceId))
        return;

    const auto catalogIds = getAudioInputSourceIds();
    const juce::String prefix = (kind == Core::PreferredAudioFromKind::kMono) ? "mono:" : "stereo:";

    if (currentSourceId.startsWith(prefix) && catalogIds.contains(currentSourceId))
        return;

    const auto preferredSourceId = Core::pickPreferredAudioFromSourceId(
        deviceType,
        deviceDetected,
        catalogIds);

    if (preferredSourceId.isEmpty())
        return;

    setAudioFromSourceId(preferredSourceId);
    bindAudioFromInputDeviceIdentity(
        Core::StandaloneAudioInputRouter::getCurrentInputDeviceName());
}
