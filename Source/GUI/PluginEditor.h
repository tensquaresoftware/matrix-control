#pragma once

#include <array>
#include <functional>
#include <memory>

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_basics/juce_gui_basics.h>

#include "Core/PluginProcessor.h"
#include "MainComponent.h"
#include "GUI/Dialogs/BankTransferProgressDialog.h"
#include "GUI/Dialogs/GettingStartedWizardDialog.h"
#include "GUI/Dialogs/GettingStartedWizardFlow.h"
#include "GUI/Helpers/EditorChromeShortcuts.h"
#include "GUI/Layout/PanelDimensions.h"
#include "Skins/Skin.h"
#include "Core/MIDI/Queue/RealtimeQueuePressureMonitor.h"

#if defined(MATRIX_SKIN_DESIGNER_DEV_LAYER)
#include "GUI/Skins/Dev/DevSkinTypes.h"
#endif

class WidgetFactory;
class HeaderPanel;
class SettingsPanel;
class SettingsAudioPage;
class SettingsMidiPage;
class SettingsWindow;
class AboutWindow;
class MasterInitConfirmDialog;
class MasterM1kmLoadChoiceDialog;
class MutatorHistoryDefragConfirmDialog;
class EpromTypePromptDialog;
class PatchNameDisplayPanel;

class PluginEditor : public juce::AudioProcessorEditor,
                     public juce::FileDragAndDropTarget,
#if JUCE_LINUX
                     public juce::TextDragAndDropTarget,
#endif
                     private juce::KeyListener,
                     private juce::ChangeListener,
                     private juce::ValueTree::Listener
{
public:
    explicit PluginEditor(PluginProcessor&);
    ~PluginEditor() override;

    TSS::ISkin& getActiveSkin() noexcept;
    float getAppliedUiScale() const noexcept { return appliedUiScale_; }

#if defined(MATRIX_SKIN_DESIGNER_DEV_LAYER)
    TSS::DevSkin::ApplyResult applyDevSkinPush(const TSS::DevSkin::PushPayload& payload);
    void clearDevSkinOverlay();
#endif

    void paint(juce::Graphics&) override;
    void resized() override;
    void visibilityChanged() override;
    void mouseDown(const juce::MouseEvent& e) override;
    void mouseMove(const juce::MouseEvent& e) override;
    void mouseDrag(const juce::MouseEvent& e) override;
    bool keyPressed(const juce::KeyPress& key) override;
    bool keyPressed(const juce::KeyPress& key, juce::Component* originatingComponent) override;

    bool isInterestedInFileDrag(const juce::StringArray& files) override;
    void fileDragEnter(const juce::StringArray& files, int x, int y) override;
    void fileDragMove(const juce::StringArray& files, int x, int y) override;
    void fileDragExit(const juce::StringArray& files) override;
    void filesDropped(const juce::StringArray& files, int x, int y) override;

#if JUCE_LINUX
    bool isInterestedInTextDrag(const juce::String& text) override;
    void textDragEnter(const juce::String& text, int x, int y) override;
    void textDragMove(const juce::String& text, int x, int y) override;
    void textDragExit(const juce::String& text) override;
    void textDropped(const juce::String& text, int x, int y) override;
#endif

    /** Refresh Settings MIDI page port lists after an OS MIDI device-list change.
        When revalidateOpenPorts is false (open-menu poll), only rebuild lists — no force-reopen. */
    void refreshMidiPortListsFromOsChange(bool revalidateOpenPorts = true);

private:
    void wireMidiPageSynthFromChange(SettingsMidiPage& midiPage);
    void wireMidiPageSynthToChange(SettingsMidiPage& midiPage);
    void wireMidiPageKeyboardFromChange(SettingsMidiPage& midiPage);
    // Nested runtime timers; bodies live in PluginEditorTimers.cpp.
    class HeaderRefreshTimer : private juce::Timer
    {
    public:
        HeaderRefreshTimer(PluginProcessor& processor, HeaderPanel& headerPanel, PluginEditor& owner);

    private:
        void timerCallback() override;
        void pollOpenMidiPopups();
        void pollRememberedMidiPorts();

        PluginProcessor& processor_;
        HeaderPanel& headerPanel_;
        PluginEditor& owner_;
        Core::RealtimeQueuePressureMonitor queuePressureMonitor_;
        int audioFromRefreshAttempts_ = 0;
        int midiPopupPollTicks_ = 0;
        int rememberedMidiPortPollTicks_ = 0;
    };

    class ClipboardFeedbackPhaseTimer : private juce::Timer,
                                        private juce::ValueTree::Listener
    {
    public:
        explicit ClipboardFeedbackPhaseTimer(juce::AudioProcessorValueTreeState& apvts);
        ~ClipboardFeedbackPhaseTimer() override;

    private:
        void timerCallback() override;
        void valueTreePropertyChanged(juce::ValueTree&, const juce::Identifier& property) override;
        void valueTreeChildAdded(juce::ValueTree&, juce::ValueTree&) override {}
        void valueTreeChildRemoved(juce::ValueTree&, juce::ValueTree&, int) override {}
        void valueTreeChildOrderChanged(juce::ValueTree&, int, int) override {}
        void valueTreeParentChanged(juce::ValueTree&) override {}
        void valueTreeRedirected(juce::ValueTree&) override;
        void syncTimerFromState();

        juce::ValueTree state_;
    };

    // Bank Utility EXPORT/IMPORT/COPY/PASTE progress modal request (see BankTransferProgressPresenter).
    struct BankTransferProgressShowRequest
    {
        juce::String title;
        juce::String message;
        juce::String detail;
        int totalSteps = 0;
        std::function<void()> onCancelRequested;
        BankTransferProgressDialog::ContentLayout layout = BankTransferProgressDialog::ContentLayout::DualLane;
    };

    // ---- Construction phases (see PluginEditor.cpp ctor for call order) ----
    void wirePatchAndMutatorBindings();
    void wireBankTransferBindings();
    void createUiShell();
    void wirePatchEditDisplayBindings();
    void restoreAndWireHeader();
    void attachEditorRuntimeListeners();

    PatchNameDisplayPanel* getPatchNameDisplayPanelIfPresent();
    void updatePatchNameDragOverlay(const juce::StringArray& files);
    void clearPatchNameDragOverlay();
    void handleSyxFilesDropped(const juce::StringArray& files);
    void handleMasterFileDropped(const juce::File& file);

    // wirePatchAndMutatorBindings() sub-bindings (PluginEditorPatchBindings.cpp).
    void setPatchFolderPickerBinding();
    void setMutatorExportFolderPickerBinding();
    void setMutatorDefragLimitGateBinding();
    void setMutatorPanelDefragRecoveryBinding();
    void setMutatorExportCollisionGateBinding();
    void setMutatorHistoryGateBinding();
    void setUnsavedEditConfirmGateBinding();
    void setM1kpSiblingSyxOverwriteConfirmGateBinding();
    void setMutatorFlushConfirmGateBinding();
    void setMutatorDeleteConfirmGateBinding();
    void setPatchSaveFilePickerBinding();
    void setPatchNameReconciliationPickerBinding();

    // wireBankTransferBindings() sub-bindings (PluginEditorBankBindings.cpp).
    void setBankExportFolderPickerBinding();
    void setBankImportFolderPickerBinding();
    void setBankImportConfirmGateBinding();
    void setBankExportOverwriteConfirmGateBinding();
    void setBankPasteConfirmGateBinding();
    void wireBankTransferProgressPresenter();
    void configureBankTransferProgressShowAndUpdate(Core::BankTransferProgressPresenter& presenter);
    void configureBankTransferProgressMessaging(Core::BankTransferProgressPresenter& presenter);

    // attachEditorRuntimeListeners() sub-binding (PluginEditorUiConstruction.cpp).
    void wireHeaderRuntimeControls(HeaderPanel& headerPanel);
    void wireSynthFromComboChange(SettingsAudioPage& audioPage);
    void wireMidiPagePortChanges(SettingsMidiPage& midiPage);
    void syncPanicFromMidiOutputState();
    void attachMidiSettingsPage(SettingsPanel& panel);

    void refreshAudioFromCombo();
    void applyAudioCatalogToSettings(SettingsAudioPage& audioPage,
                                     const juce::StringArray& names,
                                     const juce::StringArray& ids,
                                     juce::String sourceIdToRestore);
    void applyAudioCatalogSelectionOnly(const juce::StringArray& ids, juce::String sourceIdToRestore);
    void attachStandaloneAudioDeviceListener();
    void detachStandaloneAudioDeviceListener();
    void changeListenerCallback(juce::ChangeBroadcaster* source) override;
    void valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged,
                                  const juce::Identifier& property) override;
    void syncMidiPortSelectionFromState(const juce::String& propertyName);
    void scheduleAudioFromRefreshIfNeeded(const juce::String& propertyName);
    void valueTreeChildAdded(juce::ValueTree&, juce::ValueTree&) override {}
    void valueTreeChildRemoved(juce::ValueTree&, juce::ValueTree&, int) override {}
    void valueTreeChildOrderChanged(juce::ValueTree&, int, int) override {}
    void valueTreeParentChanged(juce::ValueTree&) override {}
    void valueTreeRedirected(juce::ValueTree&) override;

    bool isEscapeBlockedByOverlay() const;
    bool isEditorialUndoBlockedByModalOverlay() const;
    bool isEditorialUndoBlockedByTextFocus() const;
    void prepareEditorialUndoRedo();
    bool tryHandleEditorialUndoRedoKey(const juce::KeyPress& key);
    bool tryHandleEditorChromeKey(const juce::KeyPress& key);
    bool performEditorChromeShortcut(TSS::EditorChromeShortcut shortcut);
    void requestEditorKeyboardFocusIfNeeded();

    void openSettingsWindow();
    void closeSettingsWindow();
    void attachStandaloneAudioSettingsPage(SettingsPanel& panel);
    void showReadySettingsWindow(SettingsPanel& panel, bool isPluginMode);
    void openAboutWindow();
    void closeAboutWindow();
    void openMasterInitConfirmDialog(const juce::String& moduleDisplayName, std::function<void()> onConfirm);
    void openMasterGlobalInitConfirmDialog(std::function<void()> onConfirm);
    void closeMasterInitConfirmDialog();
    void openMasterM1kmLoadChoiceDialog(std::function<void()> onMasterSettingsOnly,
                                        std::function<void()> onFullMaster);
    void closeMasterM1kmLoadChoiceDialog();
    bool isMasterM1kmLoadChoiceDialogVisible() const;
    void openMutatorHistoryDefragConfirmDialog(std::function<void()> onConfirm);
    void closeMutatorHistoryDefragConfirmDialog();
    void openEpromTypePromptDialog();
    void closeEpromTypePromptDialog();
    void ensureEpromTypePromptDialog();
    void openGettingStartedWizard(GettingStartedWizard::Step startStep);
    void closeGettingStartedWizard();
    void maybeAutoOpenGettingStartedWizard();
    void refreshGettingStartedWizardLiveState();
    void refreshGettingStartedWizardPorts();
    void refreshGettingStartedWizardKeyboardFrom();
    void refreshGettingStartedWizardSuggestion();
    void refreshGettingStartedWizardSynthFrom();
    void markGettingStartedStepDone(GettingStartedWizard::Step step);
    void handleGettingStartedConfigureLater();
    GettingStartedWizardDialog::HostBindings makeGettingStartedHostBindings();
    void fillGettingStartedBindingState(GettingStartedWizardDialog::HostBindings& bindings);
    void wireGettingStartedBindingCallbacks(GettingStartedWizardDialog::HostBindings& bindings);
    void wireGettingStartedAppearanceCallbacks(GettingStartedWizardDialog::HostBindings& bindings);
    void wireGettingStartedPortCallbacks(GettingStartedWizardDialog::HostBindings& bindings);
    void wireGettingStartedNavCallbacks(GettingStartedWizardDialog::HostBindings& bindings);
    void wireGettingStartedLiveResolvers(GettingStartedWizardDialog::HostBindings& bindings);
    void applyEpromTypePromptSelection(int selectedId);
    void applyEpromTypePromptSpecifyLater();
    void refreshEpromTypePromptDialogLiveState();
    void refreshEpromTypePromptDialogPorts();
    void refreshEpromTypePromptDialogSuggestion();
    void applyEpromTypePromptMidiPortChange(bool isInput, const juce::String& portId);
    void handleEpromTypePromptPendingProperty();
    void handleDeviceSetupAssistantProperty(const juce::String& propertyName);
    void coerceEpromTypeForCurrentDeviceFamily();
    void showBankTransferProgressDialog(const BankTransferProgressShowRequest& request);
    void hideBankTransferProgressDialog();
    SettingsPanel* getSettingsPanelIfOpen();
    void refreshSettingsLiveDeviceStatus();
    void wireSettingsPanel(SettingsPanel& panel);
    void wireSettingsEpromAndLatency(SettingsPanel& panel);
    void restoreSettingsPresenceCheckFromState(SettingsPanel& panel);
    void wireSettingsAppearanceCombos(SettingsPanel& panel);
    void wireSettingsContextualHelpCombo(SettingsPanel& panel);
    void wireSettingsDiagnosticLogging(SettingsPanel& panel);
    void wireSettingsGettingStartedControls(SettingsPanel& panel);
    void wireSettingsPolicyCombos(SettingsPanel& panel);
    void wireSettingsInitAndMasterActions(SettingsPanel& panel);
    void wireSettingsMasterFileActions(SettingsPanel& panel);
    void syncSettingsMasterStatusFromFooter();
    void dismissSettingsMasterStatus();
    void syncSettingsMasterStatusIfVisible();
    void noteFooterPointerMoved();
    void refreshInitTemplateDeleteButtons(SettingsPanel& panel);
    bool confirmDeleteInitTemplate(const juce::String& bodyMessage);
    void wireHeaderPanel(HeaderPanel& headerPanel);
    void wireHeaderEditorialUndoRedoButtons(HeaderPanel& headerPanel);
    void restoreSettingsAppearanceFromState(SettingsPanel& panel);
    void restoreSettingsPolicyCombosFromState(SettingsPanel& panel);
    void restoreSettingsPanelFromState(SettingsPanel& panel);
    void restoreHeaderPanelFromState(HeaderPanel& headerPanel);
    void updateSettingsWindowLayout(float uiScale);
    void updateAboutWindowLayout(float uiScale);
    void updateMasterInitConfirmDialogLayout(float uiScale);
    void updateMasterM1kmLoadChoiceDialogLayout(float uiScale);
    void updateMutatorHistoryDefragConfirmDialogLayout(float uiScale);
    void updateEpromTypePromptDialogLayout(float uiScale);
    void updateGettingStartedWizardLayout(float uiScale);
    void updateBankTransferProgressDialogLayout(float uiScale);

    void applySkinFromItemId(int skinItemId, bool persistToState = true);
    void applyUiScaleFromItemId(int scaleId, bool persistToState = true);

    PluginProcessor& pluginProcessor;

    std::unique_ptr<TSS::Skin> skinBlack_;
    std::unique_ptr<TSS::Skin> skinBlackChroma_;
    std::unique_ptr<TSS::Skin> skinBlackMinimal_;
    std::unique_ptr<TSS::Skin> skinCream_;
    std::unique_ptr<TSS::Skin> skinCreamMinimal_;
    std::unique_ptr<TSS::Skin> skinCreamChroma_;
    std::array<std::unique_ptr<TSS::Skin>, TSS::ColourChartTones::kToneCount> skinTones_;
    TSS::Skin* skinForVariantId(int skinItemId) const noexcept;
#if defined(MATRIX_SKIN_DESIGNER_DEV_LAYER)
    std::unique_ptr<TSS::Skin> skinDevOverlay_;
#endif
    TSS::Skin* skin_ = nullptr;
    std::unique_ptr<WidgetFactory> widgetFactory_;
    GuiLayoutDimensions layoutDimensions_;
    std::unique_ptr<MainComponent> mainComponent_;
    std::unique_ptr<SettingsWindow> settingsWindow_;
    std::unique_ptr<AboutWindow> aboutWindow_;
    std::unique_ptr<MasterInitConfirmDialog> masterInitConfirmDialog_;
    std::unique_ptr<MasterM1kmLoadChoiceDialog> masterM1kmLoadChoiceDialog_;
    std::unique_ptr<MutatorHistoryDefragConfirmDialog> mutatorHistoryDefragConfirmDialog_;
    std::unique_ptr<EpromTypePromptDialog> epromTypePromptDialog_;
    std::unique_ptr<GettingStartedWizardDialog> gettingStartedWizardDialog_;
    std::unique_ptr<BankTransferProgressDialog> bankTransferProgressDialog_;
    float appliedUiScale_ = 1.0f;
    std::unique_ptr<HeaderRefreshTimer> headerRefreshTimer_;
    std::unique_ptr<ClipboardFeedbackPhaseTimer> clipboardFeedbackPhaseTimer_;
    juce::String lastDragAssessedPath_;
    bool lastDragAssessedValid_ = false;
    juce::String lastDragAssessedPreview_;
    // STORE-after-INIT: true while name-required must complete before Internal STORE SysEx.
    bool pendingInternalStore_ = false;
    /** True while OS/list refresh drives MIDI combos — ignore onChange (avoids wiping APVTS). */
    bool suppressMidiPortComboCallbacks_ = false;

    void updateSkin();
    void applyUiScale(float uiScale);
    void syncUiScaleFromEditor();
    void updateOverlayLayoutsForUiScale(float uiScale);
    void syncStandaloneWindowSize();

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(PluginEditor)
};
