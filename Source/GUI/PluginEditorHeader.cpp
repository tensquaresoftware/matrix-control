// Extracted from PluginEditor.cpp for modular maintenance.
// Header panel skin/scale/settings/about control wiring and state restore.

#include "PluginEditor.h"
#include "PluginEditorInternal.h"

#include "Core/Audio/StandaloneAudioInputRouter.h"
#include "Core/MIDI/MidiManager.h"
#include "GUI/About/AboutWindow.h"
#include "GUI/Panels/MainComponent/HeaderPanel/HeaderPanel.h"
#include "GUI/Settings/SettingsMidiPage.h"
#include "GUI/Settings/SettingsPanel.h"
#include "GUI/Settings/SettingsWindow.h"
#include "Shared/Definitions/PluginIDs.h"

void PluginEditor::wireHeaderPanel(HeaderPanel& headerPanel)
{
    headerPanel.onSkinSelected = [this](int skinItemId)
    {
        applySkinFromItemId(skinItemId, true);
    };

    headerPanel.onUiScaleSelected = [this](int scaleId)
    {
        applyUiScaleFromItemId(scaleId, true);
    };

    headerPanel.onUiScaleReset = [this]
    {
        applyUiScaleFromItemId(PluginIDs::Settings::ScaleLevels::k100, true);
    };

    headerPanel.onSettingsRequested = [this]
    {
        if (settingsWindow_ != nullptr && settingsWindow_->isVisible())
            closeSettingsWindow();
        else
            openSettingsWindow();
    };

    headerPanel.onAboutRequested = [this]
    {
        if (aboutWindow_ != nullptr && aboutWindow_->isVisible())
            closeAboutWindow();
        else
            openAboutWindow();
    };

    headerPanel.onPanicRequested = [this]
    {
        pluginProcessor.getMidiManager().sendPanic();
    };

    wireHeaderEditorialUndoRedoButtons(headerPanel);
}

void PluginEditor::wireHeaderEditorialUndoRedoButtons(HeaderPanel& headerPanel)
{
    headerPanel.getUndoButton().onClick = [this]
    {
        if (isEditorialUndoBlockedByTextFocus())
            return;

        if (isEditorialUndoBlockedByModalOverlay())
            return;

        if (! pluginProcessor.canPerformEditorialUndo())
            return;

        prepareEditorialUndoRedo();
        pluginProcessor.performEditorialUndo();
    };

    headerPanel.getRedoButton().onClick = [this]
    {
        if (isEditorialUndoBlockedByTextFocus())
            return;

        if (isEditorialUndoBlockedByModalOverlay())
            return;

        if (! pluginProcessor.canPerformEditorialRedo())
            return;

        prepareEditorialUndoRedo();
        pluginProcessor.performEditorialRedo();
    };
}

void PluginEditor::restoreHeaderPanelFromState(HeaderPanel& headerPanel)
{
    headerPanel.setCurrentUiScaleId(pluginProcessor.getGuiScaleId());
    headerPanel.setCurrentSkinItemId(pluginProcessor.getSkinVariantId());
}

void PluginEditor::refreshMidiPortListsFromOsChange(bool revalidateOpenPorts)
{
    // Soft dead-port clear: only when presence says not live (skipped on list-only poll).
    if (revalidateOpenPorts)
        pluginProcessor.revalidateOpenMidiPortsForUiRefresh();

    if (auto* panel = getSettingsPanelIfOpen())
    {
        if (auto* midiPage = panel->getMidiPage())
        {
            const juce::ScopedValueSetter<bool> suppressCallbacks(suppressMidiPortComboCallbacks_,
                                                                  true);
            auto& state = pluginProcessor.getApvts().state;
            SettingsMidiPage::RememberedPorts remembered;
            remembered.synthFromId =
                state.getProperty("midiInputPortId", juce::String()).toString();
            remembered.synthFromLabel =
                state.getProperty("midiInputPortLabel", juce::String()).toString();
            remembered.synthToId =
                state.getProperty("midiOutputPortId", juce::String()).toString();
            remembered.synthToLabel =
                state.getProperty("midiOutputPortLabel", juce::String()).toString();
            remembered.keyboardFromId =
                state.getProperty("keyboardFromPortId", juce::String()).toString();
            remembered.keyboardFromLabel =
                state.getProperty("keyboardFromPortLabel", juce::String()).toString();

            midiPage->populatePortLists(remembered);
            midiPage->selectSynthFromPort(remembered.synthFromId);
            midiPage->selectSynthToPort(remembered.synthToId);

            if (pluginProcessor.isStandalone())
                midiPage->selectKeyboardFromPort(remembered.keyboardFromId);
        }
    }

    syncPanicFromMidiOutputState();
    refreshEpromTypePromptDialogPorts();
}
