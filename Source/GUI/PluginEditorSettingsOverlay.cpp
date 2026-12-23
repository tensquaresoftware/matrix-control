// Settings overlay lifecycle (open/close + MIDI / standalone AUDIO page attach).

#include "PluginEditor.h"
#include "PluginEditorInternal.h"

#include "Core/Exceptions/ExceptionPropagator.h"
#include "Core/Audio/AudioPassthroughProcessor.h"
#include "Core/Audio/StandaloneAudioInputRouter.h"
#include "Core/MIDI/MidiActivityTracker.h"
#include "Core/MIDI/MidiManager.h"
#include "Core/MIDI/MidiPortStateCoherence.h"
#include "GUI/Layout/ScaledLayout.h"
#include "GUI/MainComponent.h"
#include "GUI/Panels/MainComponent/HeaderPanel/HeaderPanel.h"
#include "GUI/Settings/SettingsAudioPage.h"
#include "GUI/Settings/SettingsMidiPage.h"
#include "GUI/Helpers/SettingsMasterStatusPolicy.h"
#include "GUI/Settings/SettingsPanel.h"
#include "GUI/Settings/SettingsShellMetrics.h"
#include "GUI/Settings/SettingsWindow.h"

void PluginEditor::attachStandaloneAudioSettingsPage(SettingsPanel& panel)
{
    auto* deviceManager = Core::StandaloneAudioInputRouter::getAudioDeviceManager();
    if (deviceManager == nullptr)
        return;

    Core::StandaloneAudioInputRouter::enableInputMonitoring();
    panel.attachAudioPage(SettingsAudioPage::Config{
        .skin = skin_,
        .deviceManager = deviceManager,
        .peakLevelProvider = [this]
        {
            return pluginProcessor.getAudioPassthroughProcessor().getPeakLevel();
        },
        .onSynthFromChanged = {}});
    if (auto* audioPage = panel.getAudioPage())
        wireSynthFromComboChange(*audioPage);
}

void PluginEditor::attachMidiSettingsPage(SettingsPanel& panel)
{
    const bool isNewPage = panel.getMidiPage() == nullptr;
    if (isNewPage)
    {
        panel.attachMidiPage(SettingsMidiPage::Config{
            .skin = skin_,
            .isPluginMode = ! pluginProcessor.isStandalone(),
            .activityTrackerProvider = [this]() -> const Core::MidiActivityTracker&
            {
                return pluginProcessor.getMidiActivityTracker();
            },
            .onPortListsRefreshRequested = [this] { refreshMidiPortListsFromOsChange(); }});
    }

    auto* midiPage = panel.getMidiPage();
    if (midiPage == nullptr)
        return;

    if (isNewPage)
        wireMidiPagePortChanges(*midiPage);

    const juce::ScopedValueSetter<bool> suppressCallbacks(suppressMidiPortComboCallbacks_, true);
    auto& state = pluginProcessor.getApvts().state;
    SettingsMidiPage::RememberedPorts remembered;
    remembered.synthFromId = state.getProperty("midiInputPortId", juce::String()).toString();
    remembered.synthFromLabel = state.getProperty("midiInputPortLabel", juce::String()).toString();
    remembered.synthToId = state.getProperty("midiOutputPortId", juce::String()).toString();
    remembered.synthToLabel = state.getProperty("midiOutputPortLabel", juce::String()).toString();
    remembered.keyboardFromId = state.getProperty("keyboardFromPortId", juce::String()).toString();
    remembered.keyboardFromLabel =
        state.getProperty("keyboardFromPortLabel", juce::String()).toString();

    midiPage->populatePortLists(remembered);
    midiPage->selectSynthFromPort(remembered.synthFromId);
    midiPage->selectSynthToPort(remembered.synthToId);
    if (pluginProcessor.isStandalone())
        midiPage->selectKeyboardFromPort(remembered.keyboardFromId);
}

namespace
{
    struct MidiPortComboCommit
    {
        juce::String previousId;
        juce::String selectedId;
        bool previousListed = false;
    };

    [[nodiscard]] bool shouldApplyMidiPortComboCommit(bool suppressCallbacks,
                                                      const MidiPortComboCommit& commit)
    {
        if (suppressCallbacks)
            return false;

        return Core::shouldCommitPortComboSelection(
            commit.previousId, commit.selectedId, commit.previousListed);
    }
}

void PluginEditor::wireMidiPageSynthFromChange(SettingsMidiPage& midiPage)
{
    midiPage.getSynthFromCombo().onChange = [this, &midiPage]
    {
        MidiPortComboCommit commit;
        commit.previousId =
            pluginProcessor.getApvts().state.getProperty("midiInputPortId", juce::String()).toString();
        commit.selectedId = midiPage.getSelectedSynthFromPortId();
        commit.previousListed = midiPage.isSynthFromPortListed(commit.previousId);
        if (! shouldApplyMidiPortComboCommit(suppressMidiPortComboCallbacks_, commit))
            return;
        if (! pluginProcessor.setMidiInputPort(commit.selectedId))
        {
            midiPage.selectSynthFromPort(commit.previousId);
            if (commit.previousId.isNotEmpty())
                pluginProcessor.setMidiInputPort(commit.previousId);
        }
        if (auto* panel = getSettingsPanelIfOpen())
            panel->refreshDeviceRow();
    };
}

void PluginEditor::wireMidiPageSynthToChange(SettingsMidiPage& midiPage)
{
    midiPage.getSynthToCombo().onChange = [this, &midiPage]
    {
        MidiPortComboCommit commit;
        commit.previousId =
            pluginProcessor.getApvts().state.getProperty("midiOutputPortId", juce::String()).toString();
        commit.selectedId = midiPage.getSelectedSynthToPortId();
        commit.previousListed = midiPage.isSynthToPortListed(commit.previousId);
        if (! shouldApplyMidiPortComboCommit(suppressMidiPortComboCallbacks_, commit))
            return;
        if (! pluginProcessor.setMidiOutputPort(commit.selectedId))
        {
            midiPage.selectSynthToPort(commit.previousId);
            if (commit.previousId.isNotEmpty())
                pluginProcessor.setMidiOutputPort(commit.previousId);
        }
        syncPanicFromMidiOutputState();
        if (auto* panel = getSettingsPanelIfOpen())
            panel->refreshDeviceRow();
    };
}

void PluginEditor::wireMidiPageKeyboardFromChange(SettingsMidiPage& midiPage)
{
    auto* keyboardCombo = midiPage.getKeyboardFromCombo();
    if (keyboardCombo == nullptr)
        return;

    keyboardCombo->onChange = [this, &midiPage]
    {
        if (! pluginProcessor.isStandalone())
            return;
        MidiPortComboCommit commit;
        commit.previousId =
            pluginProcessor.getApvts().state.getProperty("keyboardFromPortId", juce::String()).toString();
        commit.selectedId = midiPage.getSelectedKeyboardFromPortId();
        commit.previousListed = midiPage.isKeyboardFromPortListed(commit.previousId);
        if (! shouldApplyMidiPortComboCommit(suppressMidiPortComboCallbacks_, commit))
            return;
        if (pluginProcessor.setKeyboardFromPort(commit.selectedId))
            return;
        midiPage.selectKeyboardFromPort(commit.previousId);
        if (commit.previousId.isNotEmpty())
            pluginProcessor.setKeyboardFromPort(commit.previousId);
    };
}

void PluginEditor::wireMidiPagePortChanges(SettingsMidiPage& midiPage)
{
    wireMidiPageSynthFromChange(midiPage);
    wireMidiPageSynthToChange(midiPage);
    wireMidiPageKeyboardFromChange(midiPage);
}

void PluginEditor::syncPanicFromMidiOutputState()
{
    if (mainComponent_ == nullptr)
        return;

    const auto outputId =
        pluginProcessor.getApvts().state.getProperty("midiOutputPortId", juce::String()).toString();
    mainComponent_->getHeaderPanel().setPanicMidiOutputAvailable(outputId.isNotEmpty());
}

void PluginEditor::openSettingsWindow()
{
    closeGettingStartedWizard();
    closeAboutWindow();
    closeMutatorHistoryDefragConfirmDialog();

    const bool isPluginMode = !pluginProcessor.isStandalone();
    if (settingsWindow_ == nullptr)
    {
        settingsWindow_ = std::make_unique<SettingsWindow>(
            *skin_,
            isPluginMode,
            [this, isPluginMode](SettingsPanel& panel)
            {
                attachMidiSettingsPage(panel);
                if (! isPluginMode)
                    attachStandaloneAudioSettingsPage(panel);
                panel.setOnSearchingWindowStarted([this]
                {
                    pluginProcessor.getMidiManager().refreshDeviceInquiryAfterPortSync();
                });
                wireSettingsPanel(panel);
            },
            [this] { closeSettingsWindow(); });
        settingsWindow_->setOnTabChanged([this, isPluginMode](int tabId)
        {
            SettingsShellMetrics::writeLastTab(pluginProcessor.getApvts().state, tabId, isPluginMode);
        });
        addChildComponent(*settingsWindow_);
    }

    auto& panel = settingsWindow_->getSettingsPanel();
    attachMidiSettingsPage(panel);
    if (! isPluginMode && panel.getAudioPage() == nullptr)
        attachStandaloneAudioSettingsPage(panel);

    // Always refresh after attach so first-open (and late Audio page attach) pick up
    // an active Dev zone overlay — construction alone uses registry-time defaults.
    settingsWindow_->setSkin(*skin_);

    const int baseWidth = layoutDimensions_.editor.width;
    const float uiScale = (baseWidth > 0)
        ? TSS::ScaledLayout::uiScaleFromEditorBounds(getWidth(), baseWidth)
        : 1.0f;
    updateSettingsWindowLayout(uiScale);
    showReadySettingsWindow(panel, isPluginMode);
}

void PluginEditor::showReadySettingsWindow(SettingsPanel& panel, bool isPluginMode)
{
    settingsWindow_->setVisible(true);
    restoreSettingsPanelFromState(panel);
    settingsWindow_->setActiveTab(SettingsShellMetrics::readAndCoerceLastTab(
        pluginProcessor.getApvts().state, isPluginMode));
    refreshSettingsLiveDeviceStatus();
    refreshAudioFromCombo();
    const auto footerMessage = pluginProcessor.getApvts().state.getProperty("uiMessageText").toString();
    if (TSS::isSettingsMasterStatusMessage(footerMessage))
        syncSettingsMasterStatusFromFooter();
    settingsWindow_->toFront(true);
    settingsWindow_->grabKeyboardFocus();
}

void PluginEditor::syncSettingsMasterStatusFromFooter()
{
    auto* panel = getSettingsPanelIfOpen();
    if (panel == nullptr)
        return;

    const auto& state = pluginProcessor.getApvts().state;
    const auto message = state.getProperty("uiMessageText").toString();
    const auto severity = state.getProperty("uiMessageSeverity").toString();
    if (! TSS::isSettingsMasterStatusMessage(message))
    {
        panel->clearMasterLoadFailure();
        return;
    }

    panel->showMasterStatus(severity != "info" && severity != "success", message);
}

void PluginEditor::dismissSettingsMasterStatus()
{
    ExceptionPropagator::clearMessage(pluginProcessor.getApvts());
    if (auto* panel = getSettingsPanelIfOpen())
        panel->clearMasterLoadFailure();
}

void PluginEditor::syncSettingsMasterStatusIfVisible()
{
    auto* panel = getSettingsPanelIfOpen();
    if (panel == nullptr)
        return;

    const auto message = pluginProcessor.getApvts().state.getProperty("uiMessageText").toString();
    if (message.isEmpty())
    {
        panel->clearMasterLoadFailure();
        return;
    }

    if (panel->isMasterStatusVisible() || TSS::isSettingsMasterStatusMessage(message))
        syncSettingsMasterStatusFromFooter();
}

void PluginEditor::closeSettingsWindow()
{
    closeMasterM1kmLoadChoiceDialog();

    if (settingsWindow_ != nullptr)
    {
        auto& panel = settingsWindow_->getSettingsPanel();
        panel.clearMasterLoadFailure();
        panel.stopLiveTimers();
        if (auto* midiPage = panel.getMidiPage())
            midiPage->setMonitoringActive(false);
        if (auto* audioPage = panel.getAudioPage())
            audioPage->setMonitoringActive(false);
        settingsWindow_->setVisible(false);
    }

    requestEditorKeyboardFocusIfNeeded();
}
