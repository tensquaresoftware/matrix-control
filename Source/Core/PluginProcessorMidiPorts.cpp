// Extracted from PluginProcessor.cpp for modular maintenance.
// MIDI port selection, persistence, deferred re-open retries and Keyboard From.

#include "PluginProcessor.h"
#include "PluginProcessorInternal.h"

#include "Core/MIDI/KeyboardFromMidiInput.h"
#include "Core/MIDI/MidiPortRememberedSelection.h"
#include "Core/MIDI/MidiPortStateCoherence.h"
#include "Core/Services/DeviceConnectionMachineDefaults.h"
#include "GUI/PluginEditor.h"
#include "MIDI/MidiManager.h"
#include "Shared/Definitions/PluginDisplayNames.h"
#include "Shared/Definitions/PluginIDs.h"

using namespace PluginProcessorInternal;

PluginProcessor::DeferredMidiPortSyncTimer::DeferredMidiPortSyncTimer(PluginProcessor& processorIn)
    : processor(processorIn)
{
}

void PluginProcessor::DeferredMidiPortSyncTimer::startRetrySeries()
{
    stopTimer();
    attemptIndex_ = 0;
    scheduleNextAttempt();
}

int PluginProcessor::DeferredMidiPortSyncTimer::delayMsForAttempt(int attemptIndex)
{
    // Standalone needs slightly longer gaps: CoreAudio device reopen can stall CoreMIDI briefly.
    if (isStandaloneWrapper())
    {
        constexpr int standaloneDelaysMs[] = { 400, 1200, 2500, 4500 };
        return standaloneDelaysMs[juce::jmin(attemptIndex, kMaxAttempts_ - 1)];
    }

    if (isVst3Wrapper())
    {
        constexpr int vstDelaysMs[] = { 400, 1200, 3000, 6000 };
        return vstDelaysMs[juce::jmin(attemptIndex, kMaxAttempts_ - 1)];
    }

    constexpr int pluginDelaysMs[] = { 300, 800, 2000, 2000 };
    return pluginDelaysMs[juce::jmin(attemptIndex, kMaxAttempts_ - 1)];
}

void PluginProcessor::DeferredMidiPortSyncTimer::scheduleNextAttempt()
{
    startTimer(delayMsForAttempt(attemptIndex_));
}

void PluginProcessor::DeferredMidiPortSyncTimer::timerCallback()
{
    stopTimer();

    const bool isLastAttempt = attemptIndex_ >= kMaxAttempts_ - 1;
    // Force close+open: after hot-plug the id can look open while the endpoint is stale.
    processor.syncMidiPortsFromStateImpl(isLastAttempt, true);

    if (!processor.arePersistedMidiPortsOpen() && !isLastAttempt)
    {
        ++attemptIndex_;
        scheduleNextAttempt();
    }
}

bool PluginProcessor::setMidiInputPort(const juce::String& deviceId)
{
    if (midiManager == nullptr)
        return false;

    if (isStandaloneWrapper()
        && Core::isMidiFromKeyboardFromConflict(
               deviceId,
               apvts.state.getProperty("keyboardFromPortId", juce::String()).toString()))
    {
        apvts.state.setProperty(
            "uiMessageText",
            juce::String(PluginDisplayNames::FooterPanel::kMidiFromKeyboardFromConflictFooter),
            nullptr);
        apvts.state.setProperty("uiMessageSeverity", "warning", nullptr);
        return false;
    }

    if (midiManager->setMidiInputPort(deviceId))
    {
        const auto openedId = deviceId.isEmpty() ? juce::String()
                                                 : midiManager->getOpenInputDeviceId();
        apvts.state.setProperty("midiInputPortId", openedId, nullptr);
        apvts.state.setProperty("midiInputPortLabel",
                              openedId.isEmpty() ? juce::String()
                                                 : Core::midiInputDisplayNameForId(openedId),
                              nullptr);
        Core::DeviceConnectionMachineDefaults::writeMidiInputPort(openedId);
        Core::clearMidiFromKeyboardFromConflictFooterIfPresent(apvts.state);
        notifyNonParameterStateChanged();
        midiManager->refreshDeviceInquiryAfterPortSync();
        return true;
    }

    return false;
}

bool PluginProcessor::setMidiOutputPort(const juce::String& deviceId)
{
    if (midiManager == nullptr)
        return false;

    if (midiManager->setMidiOutputPort(deviceId))
    {
        const auto openedId = deviceId.isEmpty() ? juce::String()
                                                 : midiManager->getOpenOutputDeviceId();
        apvts.state.setProperty("midiOutputPortId", openedId, nullptr);
        apvts.state.setProperty("midiOutputPortLabel",
                              openedId.isEmpty() ? juce::String()
                                                 : Core::midiOutputDisplayNameForId(openedId),
                              nullptr);
        Core::DeviceConnectionMachineDefaults::writeMidiOutputPort(openedId);
        notifyNonParameterStateChanged();
        midiManager->refreshDeviceInquiryAfterPortSync();
        return true;
    }

    return false;
}

bool PluginProcessor::isStandalone() const
{
    return isStandaloneWrapper();
}

bool PluginProcessor::setKeyboardFromPort(const juce::String& deviceId)
{
    if (!isStandaloneWrapper() || keyboardFromMidiInput_ == nullptr)
        return false;

    if (deviceId.isEmpty())
    {
        keyboardFromMidiInput_->closePort();
        apvts.state.setProperty("keyboardFromEnabled", false, nullptr);
        apvts.state.setProperty("keyboardFromPortId", juce::String(), nullptr);
        apvts.state.setProperty("keyboardFromPortLabel", juce::String(), nullptr);
        Core::clearMidiFromKeyboardFromConflictFooterIfPresent(apvts.state);
        return true;
    }

    if (Core::isMidiFromKeyboardFromConflict(
            apvts.state.getProperty("midiInputPortId", juce::String()).toString(),
            deviceId))
    {
        apvts.state.setProperty(
            "uiMessageText",
            juce::String(PluginDisplayNames::FooterPanel::kMidiFromKeyboardFromConflictFooter),
            nullptr);
        apvts.state.setProperty("uiMessageSeverity", "warning", nullptr);
        return false;
    }

    // Match MIDI From: leave APVTS unchanged on open failure so the editor can restore the
    // previous selection without racing a premature empty-id combo resync.
    if (! keyboardFromMidiInput_->setPort(deviceId))
        return false;

    const auto openedId = keyboardFromMidiInput_->getOpenDeviceId();
    apvts.state.setProperty("keyboardFromEnabled", true, nullptr);
    apvts.state.setProperty("keyboardFromPortId", openedId, nullptr);
    apvts.state.setProperty("keyboardFromPortLabel",
                          Core::midiInputDisplayNameForId(openedId),
                          nullptr);
    Core::clearMidiFromKeyboardFromConflictFooterIfPresent(apvts.state);
    return true;
}

void PluginProcessor::revalidateOpenMidiPortsForUiRefresh()
{
    ensureRememberedMidiPortsOpen();
}

void PluginProcessor::ensureRememberedMidiPortsOpen()
{
    if (midiManager == nullptr)
        return;

    Core::refreshRememberedMidiInput(
        *midiManager, apvts.state.getProperty("midiInputPortId", juce::String()).toString());
    Core::refreshRememberedMidiOutput(
        *midiManager, apvts.state.getProperty("midiOutputPortId", juce::String()).toString());

    if (! isStandaloneWrapper() || keyboardFromMidiInput_ == nullptr)
        return;

    const auto desiredKeyboard =
        apvts.state.getProperty("keyboardFromPortId", juce::String()).toString();
    if (desiredKeyboard.isEmpty())
        return;

    const bool available = Core::indexOfMidiDeviceIdentifier(
                               juce::MidiInput::getAvailableDevices(), desiredKeyboard)
                           >= 0;
    if (! available)
    {
        if (keyboardFromMidiInput_->isPortOpen())
            keyboardFromMidiInput_->closePort();
        return;
    }

    const auto openId = keyboardFromMidiInput_->getOpenDeviceId();
    const auto devices = juce::MidiInput::getAvailableDevices();
    const bool openAndFresh = keyboardFromMidiInput_->isPortOpen()
                              && Core::midiIdentifiersLikelySameEndpoint(openId, desiredKeyboard)
                              && Core::isExactMidiIdentifierLive(devices, openId);
    if (! openAndFresh)
        setKeyboardFromPort(desiredKeyboard);
}

juce::String PluginProcessor::getKeyboardFromOpenDeviceId() const
{
    if (keyboardFromMidiInput_ == nullptr || ! keyboardFromMidiInput_->isPortOpen())
        return {};

    return keyboardFromMidiInput_->getOpenDeviceId();
}

void PluginProcessor::syncMidiPortsFromStateImpl(bool reportOpenFailures, bool forceReopenPorts)
{
    if (midiManager == nullptr)
        return;

    syncMidiInputPortFromState(reportOpenFailures, forceReopenPorts);
    syncMidiOutputPortFromState(reportOpenFailures, forceReopenPorts);

    midiManager->refreshDeviceInquiryAfterPortSync();
}

void PluginProcessor::syncMidiInputPortFromState(bool reportOpenFailures, bool forceReopenPorts)
{
    auto inputPortId = apvts.state.getProperty("midiInputPortId", juce::String()).toString();
    const auto sanitizedId = sanitizePersistedMidiInputPortId(inputPortId);
    if (sanitizedId != inputPortId)
        apvts.state.setProperty("midiInputPortId", sanitizedId, nullptr);

    const auto keyboardFromId = apvts.state.getProperty("keyboardFromPortId", juce::String()).toString();
    if (isStandaloneWrapper() && Core::isMidiFromKeyboardFromConflict(sanitizedId, keyboardFromId))
    {
        midiManager->setMidiInputPort({}, reportOpenFailures);
        apvts.state.setProperty("midiInputPortId", juce::String(), nullptr);
        apvts.state.setProperty("midiInputPortLabel", juce::String(), nullptr);
        if (reportOpenFailures)
        {
            apvts.state.setProperty(
                "uiMessageText",
                juce::String(PluginDisplayNames::FooterPanel::kMidiFromKeyboardFromConflictFooter),
                nullptr);
            apvts.state.setProperty("uiMessageSeverity", "warning", nullptr);
        }
        return;
    }

    const bool shouldForce =
        forceReopenPorts && Core::shouldForceReopenAfterMidiDeviceListChange(sanitizedId);
    const bool opened = shouldForce ? midiManager->forceReopenInputPort(sanitizedId, reportOpenFailures)
                                    : midiManager->setMidiInputPort(sanitizedId, reportOpenFailures);
    Core::maybeAlignApvtsPortIdAfterOpenAttempt(apvts.state,
                                                "midiInputPortId",
                                                reportOpenFailures && ! forceReopenPorts,
                                                opened,
                                                sanitizedId,
                                                midiManager->getOpenInputDeviceId());
    if (opened)
        Core::maybeBackfillPortLabel(
            apvts.state,
            "midiInputPortLabel",
            midiManager->getOpenInputDeviceId(),
            Core::midiInputDisplayNameForId(midiManager->getOpenInputDeviceId()));
}

void PluginProcessor::syncMidiOutputPortFromState(bool reportOpenFailures, bool forceReopenPorts)
{
    auto outputPortId = apvts.state.getProperty("midiOutputPortId", juce::String()).toString();
    const auto sanitizedOutputPortId = sanitizePersistedMidiOutputPortId(outputPortId);

    if (sanitizedOutputPortId != outputPortId)
        apvts.state.setProperty("midiOutputPortId", sanitizedOutputPortId, nullptr);

    const bool shouldForce = forceReopenPorts
        && Core::shouldForceReopenAfterMidiDeviceListChange(sanitizedOutputPortId);
    const bool outputOpened = shouldForce
        ? midiManager->forceReopenOutputPort(sanitizedOutputPortId, reportOpenFailures)
        : midiManager->setMidiOutputPort(sanitizedOutputPortId, reportOpenFailures);
    Core::maybeAlignApvtsPortIdAfterOpenAttempt(
        apvts.state,
        "midiOutputPortId",
        reportOpenFailures && ! forceReopenPorts,
        outputOpened,
        sanitizedOutputPortId,
        midiManager->getOpenOutputDeviceId());
    if (outputOpened)
        Core::maybeBackfillPortLabel(
            apvts.state,
            "midiOutputPortLabel",
            midiManager->getOpenOutputDeviceId(),
            Core::midiOutputDisplayNameForId(midiManager->getOpenOutputDeviceId()));
}

void PluginProcessor::syncMidiPortsFromState(bool reportOpenFailures)
{
    if (midiManager == nullptr)
        return;

    if (isStandaloneWrapper())
    {
        syncMidiPortsFromStateImpl(reportOpenFailures);
        return;
    }

    runSyncOnMessageThread([this, reportOpenFailures]()
    {
        syncMidiPortsFromStateImpl(reportOpenFailures);
    });
}

bool PluginProcessor::arePersistedMidiPortsOpen() const
{
    if (midiManager == nullptr)
        return true;

    const auto inputPortId = apvts.state.getProperty("midiInputPortId", juce::String()).toString();
    if (inputPortId.isNotEmpty() && !midiManager->isInputPortOpenWithDevice(inputPortId))
        return false;

    const auto outputPortId = apvts.state.getProperty("midiOutputPortId", juce::String()).toString();
    if (outputPortId.isNotEmpty() && !midiManager->isOutputPortOpenWithDevice(outputPortId))
        return false;

    return true;
}

void PluginProcessor::restoreMidiPortsForHost()
{
    // Soft first: never permanently clear persisted From/To because CoreMIDI is still
    // settling (especially right after a heavy AudioDeviceManager reopen).
    syncMidiPortsFromStateImpl(false);

    if (! arePersistedMidiPortsOpen())
        scheduleDeferredMidiPortSync();
}

void PluginProcessor::scheduleDeferredMidiPortSync()
{
    if (deferredMidiPortSyncTimer_ == nullptr)
        return;

    runSyncOnMessageThread([this]()
    {
        if (deferredMidiPortSyncTimer_ != nullptr)
            deferredMidiPortSyncTimer_->startRetrySeries();
    });
}

void PluginProcessor::scheduleDeferredMidiPortSyncForPluginHost()
{
    // Kept as a named entry for host-restore call sites; same retry series for standalone.
    scheduleDeferredMidiPortSync();
}

void PluginProcessor::installMidiDeviceListConnection()
{
    juce::WeakReference<PluginProcessor> weakThis(this);
    midiDeviceListConnection_ = juce::MidiDeviceListConnection::make(
        [weakThis]
        {
            juce::MessageManager::callAsync(
                [weakThis]
                {
                    if (auto* self = weakThis.get())
                        self->handleMidiDeviceListChanged();
                });
        });
}

void PluginProcessor::handleMidiDeviceListChanged()
{
    // Soft open reporting: avoid permanently clearing persisted From/To on transient hot-plug
    // open failures (same rationale as deferred host MIDI reopen retries).
    // Force close+open: same id after an interface power-cycle leaves a stale JUCE endpoint.
    const auto apply = [this]()
    {
        syncMidiPortsFromStateImpl(false, true);

        if (isStandaloneWrapper())
        {
            // Keep remembered Keyboard From across offline gaps (same as SYNTH FROM/TO).
            const auto keyboardFromId =
                apvts.state.getProperty("keyboardFromPortId", juce::String()).toString();
            if (keyboardFromId.isNotEmpty())
                setKeyboardFromPort(keyboardFromId);
        }

        ensureRememberedMidiPortsOpen();

        if (! arePersistedMidiPortsOpen())
            scheduleDeferredMidiPortSync();

        // List-only UI refresh: ports already force-reopened above.
        if (auto* editor = dynamic_cast<PluginEditor*>(getActiveEditor()))
            editor->refreshMidiPortListsFromOsChange(false);
    };

    if (isStandaloneWrapper() || juce::MessageManager::getInstance()->isThisTheMessageThread())
        apply();
    else
        runSyncOnMessageThread(apply);
}

void PluginProcessor::initializeMidiPortProperties()
{
    if (!apvts.state.hasProperty("midiInputPortId"))
    {
        apvts.state.setProperty("midiInputPortId", juce::String(), nullptr);
    }
    if (!apvts.state.hasProperty("midiOutputPortId"))
    {
        apvts.state.setProperty("midiOutputPortId", juce::String(), nullptr);
    }

    if (!apvts.state.hasProperty("keyboardFromEnabled"))
    {
        apvts.state.setProperty("keyboardFromEnabled", false, nullptr);
    }

    if (!apvts.state.hasProperty("keyboardFromPortId"))
    {
        apvts.state.setProperty("keyboardFromPortId", juce::String(), nullptr);
    }

    if (apvts.state.hasProperty("guiZoomLevelId"))
    {
        const auto oldValue = apvts.state.getProperty("guiZoomLevelId");
        apvts.state.setProperty(PluginIDs::Settings::kGuiScale, oldValue, nullptr);
        apvts.state.removeProperty("guiZoomLevelId", nullptr);
    }

    if (!apvts.state.hasProperty(PluginIDs::Settings::kGuiScale))
    {
        apvts.state.setProperty(PluginIDs::Settings::kGuiScale,
                                PluginIDs::Settings::ScaleLevels::kDefault,
                                nullptr);
    }

    if (!apvts.state.hasProperty(PluginIDs::Settings::kSkinVariant))
    {
        apvts.state.setProperty(PluginIDs::Settings::kSkinVariant,
                                PluginIDs::Settings::SkinVariants::kDefault,
                                nullptr);
    }
}
