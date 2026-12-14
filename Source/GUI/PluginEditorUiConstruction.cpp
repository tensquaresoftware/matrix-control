// Extracted from PluginEditor.cpp for modular maintenance.
// Construction phases: main UI shell creation, header restore/wiring, runtime listener attachment.

#include "PluginEditor.h"
#include "PluginEditorInternal.h"

#include "Core/Audio/StandaloneAudioInputRouter.h"
#include "Core/Services/DeviceConnectionMachineDefaults.h"
#include "Core/Services/DeviceSetupDeviceRow.h"
#include "Core/Services/PatchNameEditRules.h"
#include "GUI/Factories/WidgetFactory.h"
#include "GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditPanel.h"
#include "GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditDisplaysPanel/PatchEditDisplaysPanel.h"
#include "GUI/Panels/MainComponent/BodyPanel/PatchEditPanel/PatchEditDisplaysPanel/Modules/PatchNameDisplayPanel.h"
#include "GUI/Panels/MainComponent/HeaderPanel/HeaderPanel.h"
#include "GUI/Settings/SettingsAudioPage.h"
#include "GUI/Widgets/ComboBox.h"
#include "Shared/Definitions/PluginAudioConstants.h"
#include "Shared/Definitions/PluginIDs.h"

void PluginEditor::createUiShell()
{
    skinBlack_ = TSS::Skin::create(TSS::Skin::ColourVariant::Black);
    skinBlackChroma_ = TSS::Skin::create(TSS::Skin::ColourVariant::BlackChroma);
    skinBlackMinimal_ = TSS::Skin::create(TSS::Skin::ColourVariant::BlackMinimal);
    skinCream_ = TSS::Skin::create(TSS::Skin::ColourVariant::Cream);
    skinCreamMinimal_ = TSS::Skin::create(TSS::Skin::ColourVariant::CreamMinimal);
    skinCreamChroma_ = TSS::Skin::create(TSS::Skin::ColourVariant::CreamChroma);
    for (int i = 0; i < TSS::ColourChartTones::kToneCount; ++i)
    {
        const auto tone = static_cast<TSS::ColourChartTones::ToneId>(i);
        skinTones_[static_cast<size_t>(i)] = TSS::Skin::create(
            TSS::Skin::tonesVariantFromToneId(tone));
    }

    skin_ = skinForVariantId(pluginProcessor.getSkinVariantId());

    widgetFactory_ = std::make_unique<WidgetFactory>(pluginProcessor.getApvts());
    layoutDimensions_ = WidgetFactory::buildGuiLayoutDimensions();
    TSS::ComboBox::setPopupLayoutDimensions(layoutDimensions_.popupMenu);

    setOpaque(true);
    setWantsKeyboardFocus(false);
    setInterceptsMouseClicks(true, true);

    mainComponent_ = std::make_unique<MainComponent>(MainComponentConstructionArgs{
        *skin_,
        layoutDimensions_,
        *widgetFactory_,
        pluginProcessor.getApvts(),
        pluginProcessor.getPatchFileService()});
    addAndMakeVisible(*mainComponent_);
    mainComponent_->attachLockDimmingFilm(pluginProcessor.getApvts());

    mainComponent_->setBusReorderHandler(
        [this](int fromBus, int toBus)
        {
            pluginProcessor.swapMatrixModBusContents(fromBus, toBus);
        });

    wirePatchEditDisplayBindings();

    mainComponent_->setMasterInitConfirmationGate(
        [this](const juce::String& /*initPropertyId*/,
               const juce::String& moduleDisplayName,
               std::function<void()> onConfirmed)
        {
            openMasterInitConfirmDialog(moduleDisplayName, std::move(onConfirmed));
        });

    updateSkin();
}

void PluginEditor::wirePatchEditDisplayBindings()
{
    auto& displaysPanel = mainComponent_->getBodyPanel()
        .getPatchEditPanel()
        .getPatchEditDisplaysPanel();
    auto& patchNameDisplayPanel = displaysPanel.getPatchNameDisplayPanel();

    patchNameDisplayPanel.setCanEditProvider(
        [this]() { return pluginProcessor.canEditPatchName(); });

    patchNameDisplayPanel.setRenameCommitHandler(
        [this](const juce::String& newName)
        {
            // Pending STORE: commit name locally only — STORE sendPatch is the one device write.
            pluginProcessor.commitPatchNameRename(
                newName,
                Core::PatchNameEditRules::shouldSuppressRenameAuditionForPendingStore(
                    pendingInternalStore_));
        });

    patchNameDisplayPanel.setNameRequiredOutcomeHandler(
        [this](bool success)
        {
            if (! pendingInternalStore_)
                return;

            const bool completeStore =
                Core::PatchNameEditRules::shouldCompletePendingStore(pendingInternalStore_, success);
            pendingInternalStore_ = false;

            if (completeStore)
                pluginProcessor.executeInternalPatchStore();
        });

    // Core STORE gate → arm name-required. Set pending first so a cancel-during-rearm
    // outcome cannot clear the new pending STORE before arm completes.
    pluginProcessor.setNameRequiredBeforeStoreRequest(
        [this]()
        {
            auto* panel = getPatchNameDisplayPanelIfPresent();
            if (panel == nullptr)
                return;

            // Set pending only when name-required can actually arm (avoids orphan pending).
            pendingInternalStore_ = true;
            // Re-click while armed: armNameRequired is idempotent while editing; pending stays true.
            panel->armNameRequired();
        });

    displaysPanel.setBeginEditorialTransaction(
        [this](const juce::String& name)
        {
            pluginProcessor.beginEditorialTransaction(name);
        });
}

void PluginEditor::restoreAndWireHeader()
{
    auto& headerPanel = mainComponent_->getHeaderPanel();

    const int savedScaleId = pluginProcessor.getGuiScaleId();
    const float savedUiScale = PluginIDs::Settings::ScaleLevels::getUiScale(savedScaleId);
    applyUiScale(savedUiScale);

    restoreHeaderPanelFromState(headerPanel);
    wireHeaderPanel(headerPanel);

    headerPanel.setPluginMode(!pluginProcessor.isStandalone());

    pluginProcessor.restoreMidiPortsForHost();
    syncPanicFromMidiOutputState();

    if (pluginProcessor.isStandalone())
    {
        const auto savedKeyboardFromPortId = pluginProcessor.getApvts().state.getProperty("keyboardFromPortId", juce::String()).toString();
        if (savedKeyboardFromPortId.isNotEmpty()
            && ! pluginProcessor.setKeyboardFromPort(savedKeyboardFromPortId))
        {
            // Open failure or MIDI From conflict — drop the dead selection.
            pluginProcessor.setKeyboardFromPort({});
        }

        // First-run criterion C: Input None + AUDIO FROM empty once, then set flag.
        if (Core::StandaloneAudioInputRouter::applySceneAudioSafetyDefaultsIfNeeded())
            pluginProcessor.setAudioFromSourceId({});

        refreshAudioFromCombo();

        // Launch / cross-session: Input may already match the stash without an ADM change.
        if (pluginProcessor.tryReviveSuspendedAudioFrom())
        {
            refreshAudioFromCombo();
            Core::StandaloneAudioInputRouter::enableInputMonitoring();
        }

        const float savedInputGainDb = static_cast<float>(
            pluginProcessor.getApvts().state.getProperty("inputGainDb", 0.0f));
        const int gainIndex = PluginAudioConstants::inputGainDbToIndex(savedInputGainDb);
        headerPanel.getInputGainSlider().setValue(gainIndex, juce::dontSendNotification);
        pluginProcessor.setInputGainDb(PluginAudioConstants::inputGainIndexToDb(gainIndex));
    }

    pluginProcessor.syncHardwareLatencyFromState();

    setResizable(false, false);
}

void PluginEditor::wireHeaderRuntimeControls(HeaderPanel& headerPanel)
{
    headerPanel.getInputGainSlider().onValueChange = [this, &headerPanel]
    {
        if (!pluginProcessor.isStandalone())
            return;

        const int index = static_cast<int>(std::round(headerPanel.getInputGainSlider().getValue()));
        pluginProcessor.setInputGainDb(PluginAudioConstants::inputGainIndexToDb(index));
    };
}

void PluginEditor::wireSynthFromComboChange(SettingsAudioPage& audioPage)
{
    audioPage.getSynthFromCombo().onChange = [this, &audioPage]
    {
        if (!pluginProcessor.isStandalone())
            return;

        const auto sourceId = audioPage.getSelectedSynthFromSourceId();
        pluginProcessor.setAudioFromSourceId(sourceId);

        if (sourceId.isNotEmpty())
        {
            pluginProcessor.bindAudioFromInputDeviceIdentity(
                Core::StandaloneAudioInputRouter::getCurrentInputDeviceName());
        }
        else
        {
            // Explicit NO INPUT while the interface is absent: do not revive the old channel.
            pluginProcessor.clearSuspendedAudioFrom();
        }
    };
}

void PluginEditor::attachEditorRuntimeListeners()
{
    auto& headerPanel = mainComponent_->getHeaderPanel();

    wireHeaderRuntimeControls(headerPanel);

    headerRefreshTimer_ = std::make_unique<HeaderRefreshTimer>(pluginProcessor, headerPanel, *this);
    clipboardFeedbackPhaseTimer_ = std::make_unique<ClipboardFeedbackPhaseTimer>(pluginProcessor.getApvts());
    attachStandaloneAudioDeviceListener();
    pluginProcessor.getApvts().state.addListener(this);

    // GS-3: GETTING STARTED owns first-run onboarding (Device Setup no longer auto-opens).
    if (Core::shouldAutoOpenDeviceSetupAtEditorAttach())
        openEpromTypePromptDialog();
    maybeAutoOpenGettingStartedWizard();

    setWantsKeyboardFocus(true);
    setFocusContainerType(juce::Component::FocusContainerType::keyboardFocusContainer);
    addKeyListener(this);
    mainComponent_->addKeyListener(this);
    mainComponent_->setEditorialUndoRedoKeyHandler(
        [this](const juce::KeyPress& key)
        {
            return tryHandleEditorialUndoRedoKey(key) || tryHandleEditorChromeKey(key);
        });
    syncUiScaleFromEditor();
    repaint();

    // With no focused descendant, Cmd/Ctrl shortcuts never reach PluginEditor /
    // MainComponent and the OS beeps instead. Request for Standalone and hosted;
    // visibilityChanged retries when the peer becomes showing later (cold-show race).
    requestEditorKeyboardFocusIfNeeded();
}
