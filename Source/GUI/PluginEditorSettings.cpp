// Extracted from PluginEditor.cpp for modular maintenance.
// Settings panel restore-from-state + control wiring.

#include "PluginEditor.h"
#include "PluginEditorInternal.h"

#include "Core/MIDI/MidiManager.h"
#include "Core/Services/DeviceConnectionMachineDefaults.h"
#include "Core/Services/DeviceTypeRegistry.h"
#include "Core/Services/EpromTypePolicy.h"
#include "Core/Services/PatchNameDisplayMode.h"
#include "GUI/Dialogs/MasterM1kmLoadChoiceDialog.h"
#include "GUI/Dialogs/MutatorHistoryDefragConfirmDialog.h"
#include "GUI/Helpers/ContextualHelpOverlay.h"
#include "GUI/Helpers/StickyInfoMessagePolicy.h"
#include "GUI/Layout/ScaledLayout.h"
#include "GUI/Settings/SettingsPanel.h"
#include "Shared/Definitions/MatrixDeviceTypes.h"
#include "Shared/Definitions/PluginDisplayNames.h"
#include "Shared/Definitions/PluginIDs.h"
#include "Core/Models/MasterModel.h"
#include "Core/Services/MasterM1kmCodec.h"
#include "Core/Services/MasterM1kmLoadPolicy.h"

namespace
{
    int normalizeComputerPatchesNamesPolicy(int policyRaw)
    {
        using namespace PluginIDs::Settings::ComputerPatchesNamesPolicy;

        if (policyRaw == kDisplaySysexNames || policyRaw == kDisplayFileNames
            || policyRaw == kAskOncePerLoad)
            return policyRaw;

        return kDefault;
    }

    int readNormalizedProperty(juce::ValueTree& state,
                               const char* propertyId,
                               int defaultValue,
                               const std::function<int(int)>& normalize)
    {
        const int raw = static_cast<int>(state.getProperty(propertyId, defaultValue));
        const int normalized = normalize(raw);
        if (normalized != raw)
            state.setProperty(propertyId, normalized, nullptr);
        return normalized;
    }

    // Warn policies share ALWAYS WARN / NEVER WARN ids; anything else restores ALWAYS WARN.
    struct WarnPolicyIds
    {
        const char* propertyId;
        int alwaysWarn;
        int neverWarn;
    };

    constexpr WarnPolicyIds kUnsavedStateWarn{ PluginIDs::Settings::kUnsavedStatePolicy,
                                               PluginIDs::Settings::UnsavedStatePolicy::kAlwaysWarn,
                                               PluginIDs::Settings::UnsavedStatePolicy::kNeverWarn };
    constexpr WarnPolicyIds kDeleteWarn{ PluginIDs::Settings::kDeleteWarningPolicy,
                                         PluginIDs::Settings::DeleteWarningPolicy::kAlwaysWarn,
                                         PluginIDs::Settings::DeleteWarningPolicy::kNeverWarn };
    constexpr WarnPolicyIds kUnsavedMutationsWarn{ PluginIDs::Settings::kUnsavedMutationsPolicy,
                                                   PluginIDs::Settings::UnsavedMutationsPolicy::kAlwaysWarn,
                                                   PluginIDs::Settings::UnsavedMutationsPolicy::kNeverWarn };

    void restoreWarnPolicyCombo(TSS::ComboBox& combo, juce::ValueTree& state, const WarnPolicyIds& ids)
    {
        combo.setSelectedId(
            readNormalizedProperty(state,
                                   ids.propertyId,
                                   ids.alwaysWarn,
                                   [&ids](int raw) { return raw == ids.neverWarn ? raw : ids.alwaysWarn; }),
            juce::dontSendNotification);
    }

    void bindWarnPolicyCombo(PluginProcessor& processor, TSS::ComboBox& combo, const WarnPolicyIds& ids)
    {
        combo.onChange = [&processor, &combo, &ids]
        {
            const int selectedId = combo.getSelectedId();
            if (selectedId != ids.alwaysWarn && selectedId != ids.neverWarn)
                return;
            processor.getApvts().state.setProperty(ids.propertyId, selectedId, nullptr);
        };
    }
}

void PluginEditor::restoreSettingsPolicyCombosFromState(SettingsPanel& panel)
{
    auto& state = pluginProcessor.getApvts().state;

    panel.getInfoMessageCombo().setSelectedId(
        readNormalizedProperty(state,
                               PluginIDs::Settings::kInfoMessage,
                               PluginIDs::Settings::InfoMessage::kDefault,
                               TSS::normalizeInfoMessagePreference),
        juce::dontSendNotification);

    panel.getContextualHelpCombo().setSelectedId(
        readNormalizedProperty(state,
                               PluginIDs::Settings::kContextualHelp,
                               PluginIDs::Settings::ContextualHelp::kDefault,
                               TSS::normalizeContextualHelpPreference),
        juce::dontSendNotification);

    panel.getMatrix1000PatchesCombo().setSelectedId(
        readNormalizedProperty(state,
                               PluginIDs::Settings::kMatrix1000PatchesNamesMode,
                               PluginIDs::Settings::Matrix1000PatchesNamesMode::kDefault,
                               [](int raw) { return Core::PatchNameDisplay::normalize(raw); }),
        juce::dontSendNotification);

    panel.getComputerPatchesCombo().setSelectedId(
        readNormalizedProperty(state,
                               PluginIDs::Settings::kComputerPatchesNamesPolicy,
                               PluginIDs::Settings::ComputerPatchesNamesPolicy::kDefault,
                               normalizeComputerPatchesNamesPolicy),
        juce::dontSendNotification);

    restoreWarnPolicyCombo(panel.getUnsavedStateCombo(), state, kUnsavedStateWarn);
    restoreWarnPolicyCombo(panel.getDeleteWarningCombo(), state, kDeleteWarn);
    restoreWarnPolicyCombo(panel.getUnsavedMutationsCombo(), state, kUnsavedMutationsWarn);

    panel.getDiagnosticLoggingCombo().setSelectedId(
        readNormalizedProperty(state,
                               PluginIDs::Settings::kDiagnosticLogging,
                               PluginIDs::Settings::DiagnosticLogging::kDefault,
                               [](int raw)
                               {
                                   using namespace PluginIDs::Settings::DiagnosticLogging;
                                   return (raw == kOn) ? kOn : kOff;
                               }),
        juce::dontSendNotification);
}

void PluginEditor::restoreSettingsPanelFromState(SettingsPanel& panel)
{
    auto& state = pluginProcessor.getApvts().state;

    const auto deviceType = Core::DeviceTypeRegistry::fromApvtsProperty(
        state.getProperty(MatrixDeviceTypes::kApvtsPropertyName));
    panel.setDeviceType(deviceType);

    if (!pluginProcessor.isStandalone())
        panel.getHardwareLatencySlider().setValue(pluginProcessor.getHardwareLatencyMs(), juce::dontSendNotification);

    const int epromType = readNormalizedProperty(state,
                                                 PluginIDs::Settings::kEpromType,
                                                 PluginIDs::Settings::EpromType::kDefault,
                                                 [](int raw) { return Core::EpromTypePolicy::normalize(raw); });
    const int coerced = panel.refreshEpromTypeItems(epromType, PluginEditorInternal::epromInquiryPopupMarkerFromState(state));
    if (coerced != epromType)
    {
        state.setProperty(PluginIDs::Settings::kEpromType, coerced, nullptr);
        pluginProcessor.getMidiManager().refreshSysExDelayFromSettings();
    }

    restoreSettingsPresenceCheckFromState(panel);
    restoreSettingsAppearanceFromState(panel);
    restoreSettingsPolicyCombosFromState(panel);
    refreshInitTemplateDeleteButtons(panel);
    panel.refreshDefragHistoryEnablement(pluginProcessor.hasMutationHistory());
}

void PluginEditor::refreshInitTemplateDeleteButtons(SettingsPanel& panel)
{
    panel.refreshInitTemplateDeleteEnablement(pluginProcessor.patchInitTemplateExists(),
                                              pluginProcessor.masterInitTemplateExists());
}

bool PluginEditor::confirmDeleteInitTemplate(const juce::String& bodyMessage)
{
    namespace Dialog = PluginDisplayNames::Dialogs::DeleteInitTemplateConfirm;

    return PluginEditorInternal::showOrderedConfirmAlert({
               juce::MessageBoxIconType::WarningIcon,
               Dialog::kTitle,
               bodyMessage,
               Dialog::kCancel,
               Dialog::kDelete,
               this
           })
           == 1;
}

void PluginEditor::wireSettingsInitAndMasterActions(SettingsPanel& panel)
{
    panel.getPatchSaveAsInitButton().onClick = [this, &panel]
    {
        pluginProcessor.savePatchAsInitTemplate();
        refreshInitTemplateDeleteButtons(panel);
    };

    panel.getMasterSaveAsInitButton().onClick = [this, &panel]
    {
        pluginProcessor.saveMasterAsInitTemplate();
        refreshInitTemplateDeleteButtons(panel);
        syncSettingsMasterStatusFromFooter();
    };

    panel.getPatchDeleteInitButton().onClick = [this, &panel]
    {
        if (! confirmDeleteInitTemplate(PluginDisplayNames::Dialogs::DeleteInitTemplateConfirm::kBodyPatch))
            return;

        pluginProcessor.deletePatchInitTemplate();
        refreshInitTemplateDeleteButtons(panel);
    };

    panel.getMasterDeleteInitButton().onClick = [this, &panel]
    {
        if (! confirmDeleteInitTemplate(PluginDisplayNames::Dialogs::DeleteInitTemplateConfirm::kBodyMaster))
            return;

        pluginProcessor.deleteMasterInitTemplate();
        refreshInitTemplateDeleteButtons(panel);
        syncSettingsMasterStatusFromFooter();
    };

    panel.getMasterInitButton().onClick = [this]
    {
        openMasterGlobalInitConfirmDialog([this] {
            pluginProcessor.initAllMasterModulesFromTemplate();
            syncSettingsMasterStatusFromFooter();
        });
    };

    panel.getDefragHistoryButton().onClick = [this]
    {
        if (! pluginProcessor.hasMutationHistory())
            return;

        openMutatorHistoryDefragConfirmDialog([this]
        {
            pluginProcessor.defragMutationHistory();
        });
    };

    wireSettingsMasterFileActions(panel);
}

void PluginEditor::wireSettingsMasterFileActions(SettingsPanel& panel)
{
    panel.getMasterLoadButton().onClick = [this]
    {
        const auto file = PluginEditorInternal::browseForFileToOpenSync(
            this,
            PluginDisplayNames::Settings::kLoadMasterDialogTitle,
            {},
            "*.syx;*.m1km");

        if (file.getFullPathName().isEmpty())
            return;

        if (Core::MasterM1kmCodec::hasExtension(file))
        {
            auto packed = std::make_shared<std::array<juce::uint8, Core::MasterModel::kBufferSize>>();
            if (! pluginProcessor.tryDecodeMasterM1kmUserFile(file, packed->data()))
            {
                syncSettingsMasterStatusFromFooter();
                return;
            }

            openMasterM1kmLoadChoiceDialog(
                [this, packed] {
                    pluginProcessor.commitMasterM1kmUserLoad(
                        packed->data(), Core::MasterM1kmGroupsPolicy::kMasterSettingsOnly);
                    syncSettingsMasterStatusFromFooter();
                },
                [this, packed] {
                    pluginProcessor.commitMasterM1kmUserLoad(
                        packed->data(), Core::MasterM1kmGroupsPolicy::kFullMaster);
                    syncSettingsMasterStatusFromFooter();
                });
            return;
        }

        pluginProcessor.loadMasterFromUserFile(file);
        syncSettingsMasterStatusFromFooter();
    };

    panel.getMasterSaveAsButton().onClick = [this] {
        const auto file = PluginEditorInternal::browseForFileToSaveSync(
            this,
            PluginDisplayNames::Settings::kSaveMasterAsDialogTitle,
            juce::File().getChildFile("Master.syx"),
            "*.syx");

        if (file.getFullPathName().isNotEmpty())
        {
            pluginProcessor.saveMasterToUserFile(file);
            syncSettingsMasterStatusFromFooter();
        }
    };
}

void PluginEditor::updateMasterM1kmLoadChoiceDialogLayout(float uiScale)
{
    if (masterM1kmLoadChoiceDialog_ == nullptr)
        return;

    masterM1kmLoadChoiceDialog_->setUiScale(uiScale);
    masterM1kmLoadChoiceDialog_->setBounds(getLocalBounds());
}

void PluginEditor::openMasterM1kmLoadChoiceDialog(std::function<void()> onMasterSettingsOnly,
                                                  std::function<void()> onFullMaster)
{
    closeAboutWindow();
    closeGettingStartedWizard();
    closeMasterInitConfirmDialog();
    closeMutatorHistoryDefragConfirmDialog();
    closeEpromTypePromptDialog();
    hideBankTransferProgressDialog();

    if (masterM1kmLoadChoiceDialog_ == nullptr)
    {
        masterM1kmLoadChoiceDialog_ = std::make_unique<MasterM1kmLoadChoiceDialog>(
            *skin_,
            [this] { closeMasterM1kmLoadChoiceDialog(); });
        addChildComponent(*masterM1kmLoadChoiceDialog_);
    }
    else
    {
        masterM1kmLoadChoiceDialog_->setSkin(*skin_);
    }

    masterM1kmLoadChoiceDialog_->prepareForShow(std::move(onMasterSettingsOnly),
                                                std::move(onFullMaster));

    const int baseWidth = layoutDimensions_.editor.width;
    const float uiScale = (baseWidth > 0)
        ? TSS::ScaledLayout::uiScaleFromEditorBounds(getWidth(), baseWidth)
        : 1.0f;
    updateMasterM1kmLoadChoiceDialogLayout(uiScale);

    masterM1kmLoadChoiceDialog_->setVisible(true);
    masterM1kmLoadChoiceDialog_->toFront(true);
    masterM1kmLoadChoiceDialog_->grabKeyboardFocus();
}

void PluginEditor::closeMasterM1kmLoadChoiceDialog()
{
    if (masterM1kmLoadChoiceDialog_ != nullptr)
        masterM1kmLoadChoiceDialog_->setVisible(false);

    requestEditorKeyboardFocusIfNeeded();
}

bool PluginEditor::isMasterM1kmLoadChoiceDialogVisible() const
{
    return masterM1kmLoadChoiceDialog_ != nullptr && masterM1kmLoadChoiceDialog_->isVisible();
}

void PluginEditor::wireSettingsContextualHelpCombo(SettingsPanel& panel)
{
    panel.getInfoMessageCombo().onChange = [this, &panel]
    {
        using namespace PluginIDs::Settings::InfoMessage;
        const int id = panel.getInfoMessageCombo().getSelectedId();
        if (id == kKeep || id == kAutoClear)
            pluginProcessor.getApvts().state.setProperty(PluginIDs::Settings::kInfoMessage, id, nullptr);
    };

    panel.getContextualHelpCombo().onChange = [this, &panel]
    {
        using namespace PluginIDs::Settings::ContextualHelp;
        const int selectedId = panel.getContextualHelpCombo().getSelectedId();
        if (selectedId != kShow && selectedId != kHide)
            return;
        pluginProcessor.getApvts().state.setProperty(
            PluginIDs::Settings::kContextualHelp, selectedId, nullptr);
    };
}

void PluginEditor::wireSettingsPolicyCombos(SettingsPanel& panel)
{
    panel.getMatrix1000PatchesCombo().onChange = [this, &panel]
    {
        using namespace PluginIDs::Settings::Matrix1000PatchesNamesMode;
        const int selectedId = panel.getMatrix1000PatchesCombo().getSelectedId();
        if (selectedId != kDisplayMusicalNames && selectedId != kDisplayHardwareNames)
            return;
        pluginProcessor.getApvts().state.setProperty(
            PluginIDs::Settings::kMatrix1000PatchesNamesMode, selectedId, nullptr);
        pluginProcessor.refreshPatchNameDisplayForSettingsMode();
    };

    panel.getComputerPatchesCombo().onChange = [this, &panel]
    {
        using namespace PluginIDs::Settings::ComputerPatchesNamesPolicy;
        const int selectedId = panel.getComputerPatchesCombo().getSelectedId();
        if (selectedId != kDisplaySysexNames && selectedId != kDisplayFileNames
            && selectedId != kAskOncePerLoad)
            return;
        pluginProcessor.getApvts().state.setProperty(
            PluginIDs::Settings::kComputerPatchesNamesPolicy, selectedId, nullptr);

        // DISPLAY SYSEX / FILE NAMES: refresh PATCH NAME for an already-loaded computer patch.
        // ASK ONCE PER LOAD is load-time only — do not prompt from Settings.
        if (selectedId == kDisplaySysexNames || selectedId == kDisplayFileNames)
            pluginProcessor.refreshComputerPatchNameDisplayForSettingsPolicy();
    };

    bindWarnPolicyCombo(pluginProcessor, panel.getUnsavedStateCombo(), kUnsavedStateWarn);
    bindWarnPolicyCombo(pluginProcessor, panel.getDeleteWarningCombo(), kDeleteWarn);
    bindWarnPolicyCombo(pluginProcessor, panel.getUnsavedMutationsCombo(), kUnsavedMutationsWarn);
}

void PluginEditor::wireSettingsPanel(SettingsPanel& panel)
{
    wireSettingsEpromAndLatency(panel);
    wireSettingsAppearanceCombos(panel);
    wireSettingsContextualHelpCombo(panel);
    wireSettingsDiagnosticLogging(panel);
    wireSettingsGettingStartedControls(panel);
    wireSettingsPolicyCombos(panel);
    wireSettingsInitAndMasterActions(panel);
    panel.setOnMasterStatusDismiss([this] { dismissSettingsMasterStatus(); });
}

void PluginEditor::updateMutatorHistoryDefragConfirmDialogLayout(float uiScale)
{
    if (mutatorHistoryDefragConfirmDialog_ == nullptr)
        return;

    mutatorHistoryDefragConfirmDialog_->setUiScale(uiScale);
    mutatorHistoryDefragConfirmDialog_->setBounds(getLocalBounds());
}

void PluginEditor::openMutatorHistoryDefragConfirmDialog(std::function<void()> onConfirm)
{
    closeGettingStartedWizard();
    closeSettingsWindow();
    closeAboutWindow();
    closeMasterInitConfirmDialog();
    closeMasterM1kmLoadChoiceDialog();

    if (mutatorHistoryDefragConfirmDialog_ == nullptr)
    {
        mutatorHistoryDefragConfirmDialog_ = std::make_unique<MutatorHistoryDefragConfirmDialog>(
            *skin_,
            [this] { closeMutatorHistoryDefragConfirmDialog(); });
        addChildComponent(*mutatorHistoryDefragConfirmDialog_);
    }
    else
    {
        mutatorHistoryDefragConfirmDialog_->setSkin(*skin_);
    }

    mutatorHistoryDefragConfirmDialog_->prepareForShow(std::move(onConfirm));

    const int baseWidth = layoutDimensions_.editor.width;
    const float uiScale = (baseWidth > 0)
        ? TSS::ScaledLayout::uiScaleFromEditorBounds(getWidth(), baseWidth)
        : 1.0f;
    updateMutatorHistoryDefragConfirmDialogLayout(uiScale);

    mutatorHistoryDefragConfirmDialog_->setVisible(true);
    mutatorHistoryDefragConfirmDialog_->toFront(true);
    mutatorHistoryDefragConfirmDialog_->grabKeyboardFocus();
}

void PluginEditor::closeMutatorHistoryDefragConfirmDialog()
{
    if (mutatorHistoryDefragConfirmDialog_ != nullptr)
        mutatorHistoryDefragConfirmDialog_->setVisible(false);

    requestEditorKeyboardFocusIfNeeded();
}
