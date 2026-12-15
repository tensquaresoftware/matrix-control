// Extracted from SettingsPanel.cpp for modular maintenance.
// Widget construction and initial combo wiring for the settings dialog.

#include "SettingsPanel.h"

#include "Core/Audio/HardwareLatency.h"
#include "GUI/Looks/LookBuilders.h"
#include "GUI/Skins/SkinCatalog.h"
#include "GUI/Skins/SkinValues.h"
#include "GUI/Skins/ISkin.h"
#include "Shared/Definitions/PluginDisplayNames.h"
#include "Shared/Definitions/PluginIDs.h"

std::unique_ptr<TSS::Label> SettingsPanel::makeLabel(TSS::ISkin& skin, int width, const juce::String& text)
{
    return std::make_unique<TSS::Label>(width,
                                        kControlHeight_,
                                        TSS::labelLookFromSkin(skin),
                                        TSS::LabelConfig{ .text = text });
}

std::unique_ptr<TSS::ComboBox> SettingsPanel::makeCombo(TSS::ISkin& skin, int width)
{
    return std::make_unique<TSS::ComboBox>(width,
                                           kControlHeight_,
                                           TSS::comboBoxLookForZone(skin, TSS::SkinZone::kModales),
                                           TSS::ComboBox::PopupMode::Scrollable);
}

std::unique_ptr<TSS::Button> SettingsPanel::makeButton(TSS::ISkin& skin, int width, const juce::String& text)
{
    return std::make_unique<TSS::Button>(width, kControlHeight_, TSS::buttonLookFromSkin(skin), text);
}

void SettingsPanel::setupInterfaceSection(TSS::ISkin& skin)
{
    uiScaleLabel_ = makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kUiScaleRowLabel);
    uiScaleCombo_ = makeCombo(skin, kComboWidth_);
    skinLabel_ = makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kSkinRowLabel);
    skinCombo_ = makeCombo(skin, kComboWidth_);
    infoMessageLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kInfoMessageLabel);
    infoMessageCombo_ = makeCombo(skin, kComboWidth_);
    contextualHelpLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kContextualHelpLabel);
    contextualHelpCombo_ = makeCombo(skin, kComboWidth_);
    addAndMakeVisible(*uiScaleLabel_);
    addAndMakeVisible(*uiScaleCombo_);
    addAndMakeVisible(*skinLabel_);
    addAndMakeVisible(*skinCombo_);
    addAndMakeVisible(*infoMessageLabel_);
    addAndMakeVisible(*infoMessageCombo_);
    addAndMakeVisible(*contextualHelpLabel_);
    addAndMakeVisible(*contextualHelpCombo_);
}

void SettingsPanel::setupGettingStartedSection(TSS::ISkin& skin)
{
    setupWizardLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kSetupWizardLabel);
    gettingStartedAutoOpenCombo_ = makeCombo(skin, kComboWidth_);
    runSetupAgainButton_ =
        makeButton(skin, kComboWidth_, PluginDisplayNames::Settings::kRunSetupAgainButton);

    addAndMakeVisible(*setupWizardLabel_);
    addAndMakeVisible(*gettingStartedAutoOpenCombo_);
    addAndMakeVisible(*runSetupAgainButton_);
}

void SettingsPanel::setupDeviceSection(TSS::ISkin& skin)
{
    deviceLabel_ = makeLabel(skin, kLabelWidth_, PluginDisplayNames::FooterPanel::kDeviceLabel);
    deviceValueField_ = std::make_unique<TSS::ReadOnlyValueField>(skin);
    hardwareLatencyLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kHardwareLatencyLabel);
    hardwareLatencySlider_ = std::make_unique<TSS::Slider>(
        kSliderWidth_,
        kControlHeight_,
        TSS::sliderLookForZone(skin, TSS::SkinZone::kModales),
        TSS::SliderConfig{
            .minValue = Core::HardwareLatency::kMinMs,
            .maxValue = Core::HardwareLatency::kMaxMs,
            .defaultValue = Core::HardwareLatency::kMinMs,
            .step = Core::HardwareLatency::kStepMs,
            .unit = "ms"});
    presenceCheckLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kPresenceCheckLabel);
    presenceCheckCombo_ = makeCombo(skin, kComboWidth_);
    epromTypeLabel_ = makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kEpromTypeLabel);
    epromTypeCombo_ = makeCombo(skin, kComboWidth_);

    addAndMakeVisible(*deviceLabel_);
    addChildComponent(*deviceValueField_);
    addAndMakeVisible(*presenceCheckLabel_);
    addAndMakeVisible(*presenceCheckCombo_);
    addAndMakeVisible(*hardwareLatencyLabel_);
    addAndMakeVisible(*hardwareLatencySlider_);
    addAndMakeVisible(*epromTypeLabel_);
    addAndMakeVisible(*epromTypeCombo_);
}

void SettingsPanel::setupPatchSection(TSS::ISkin& skin)
{
    matrix1000PatchesLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kMatrix1000PatchesLabel);
    matrix1000PatchesCombo_ = makeCombo(skin, kComboWidth_);
    computerPatchesLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kComputerPatchesLabel);
    computerPatchesCombo_ = makeCombo(skin, kComboWidth_);
    unsavedStateLabel_ = makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kUnsavedStateLabel);
    unsavedStateCombo_ = makeCombo(skin, kComboWidth_);
    patchInitTemplateLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kInitTemplateLabel);
    patchSaveAsInitButton_ =
        makeButton(skin, kSaveAsInitWidth_, PluginDisplayNames::Settings::kSaveAsInitButton);
    patchDeleteInitButton_ =
        makeButton(skin, kDeleteInitWidth_, PluginDisplayNames::Settings::kDeleteButton);

    addAndMakeVisible(*matrix1000PatchesLabel_);
    addAndMakeVisible(*matrix1000PatchesCombo_);
    addAndMakeVisible(*computerPatchesLabel_);
    addAndMakeVisible(*computerPatchesCombo_);
    addAndMakeVisible(*unsavedStateLabel_);
    addAndMakeVisible(*unsavedStateCombo_);
    addAndMakeVisible(*patchInitTemplateLabel_);
    addAndMakeVisible(*patchSaveAsInitButton_);
    addAndMakeVisible(*patchDeleteInitButton_);
}

void SettingsPanel::setupPatchMutatorSection(TSS::ISkin& skin)
{
    deleteWarningLabel_ = makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kDeleteWarningLabel);
    deleteWarningCombo_ = makeCombo(skin, kComboWidth_);
    unsavedMutationsLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kUnsavedMutationsLabel);
    unsavedMutationsCombo_ = makeCombo(skin, kComboWidth_);
    defragHistoryLabel_ = makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kDefragHistoryLabel);
    defragHistoryButton_ =
        makeButton(skin, kDefragButtonWidth_, PluginDisplayNames::Settings::kDefragButton);
    defragHistoryButton_->setEnabled(false);

    addAndMakeVisible(*deleteWarningLabel_);
    addAndMakeVisible(*deleteWarningCombo_);
    addAndMakeVisible(*unsavedMutationsLabel_);
    addAndMakeVisible(*unsavedMutationsCombo_);
    addAndMakeVisible(*defragHistoryLabel_);
    addAndMakeVisible(*defragHistoryButton_);
}


void SettingsPanel::setupSupportSection(TSS::ISkin& skin)
{
    diagnosticLoggingLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kDiagnosticLoggingLabel);
    diagnosticLoggingCombo_ = makeCombo(skin, kComboWidth_);
    openLogFolderButton_ =
        makeButton(skin, kComboWidth_, PluginDisplayNames::Settings::kOpenLogFolderButton);

    addAndMakeVisible(*diagnosticLoggingLabel_);
    addAndMakeVisible(*diagnosticLoggingCombo_);
    addAndMakeVisible(*openLogFolderButton_);
}

void SettingsPanel::setupMasterSection(TSS::ISkin& skin)
{
    masterUtilityLabel_ = makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kUtilityLabel);
    masterLoadButton_ = makeButton(skin, kUtilityLoadWidth_, PluginDisplayNames::Settings::kLoadButton);
    masterSaveAsButton_ =
        makeButton(skin, kUtilitySaveAsWidth_, PluginDisplayNames::Settings::kSaveAsButton);
    masterInitButton_ = makeButton(skin, kUtilityInitWidth_, PluginDisplayNames::Settings::kInitButton);
    masterInitTemplateLabel_ =
        makeLabel(skin, kLabelWidth_, PluginDisplayNames::Settings::kInitTemplateLabel);
    masterSaveAsInitButton_ =
        makeButton(skin, kSaveAsInitWidth_, PluginDisplayNames::Settings::kSaveAsInitButton);
    masterDeleteInitButton_ =
        makeButton(skin, kDeleteInitWidth_, PluginDisplayNames::Settings::kDeleteButton);

    addAndMakeVisible(*masterUtilityLabel_);
    addAndMakeVisible(*masterLoadButton_);
    addAndMakeVisible(*masterSaveAsButton_);
    addAndMakeVisible(*masterInitButton_);
    addAndMakeVisible(*masterInitTemplateLabel_);
    addAndMakeVisible(*masterSaveAsInitButton_);
    addAndMakeVisible(*masterDeleteInitButton_);
}

void SettingsPanel::populateAppearanceComboItems()
{
    using namespace PluginIDs::Settings::ScaleLevels;
    uiScaleCombo_->addItem(PluginDisplayNames::ChoiceLists::ScaleLevels::k50, k50);
    uiScaleCombo_->addItem(PluginDisplayNames::ChoiceLists::ScaleLevels::k75, k75);
    uiScaleCombo_->addItem(PluginDisplayNames::ChoiceLists::ScaleLevels::k100, k100);
    uiScaleCombo_->addItem(PluginDisplayNames::ChoiceLists::ScaleLevels::k125, k125);
    uiScaleCombo_->addItem(PluginDisplayNames::ChoiceLists::ScaleLevels::k150, k150);
    uiScaleCombo_->addItem(PluginDisplayNames::ChoiceLists::ScaleLevels::k175, k175);
    uiScaleCombo_->addItem(PluginDisplayNames::ChoiceLists::ScaleLevels::k200, k200);

    TSS::SkinCatalog::populateFlatSkinCombo(*skinCombo_);
}

void SettingsPanel::populateComboItems()
{
    populateAppearanceComboItems();

    using namespace PluginIDs::Settings::InfoMessage;
    infoMessageCombo_->addItem(PluginDisplayNames::Settings::kKeep, kKeep);
    infoMessageCombo_->addItem(PluginDisplayNames::Settings::kAutoClear, kAutoClear);

    using namespace PluginIDs::Settings::ContextualHelp;
    contextualHelpCombo_->addItem(PluginDisplayNames::Settings::kShow, kShow);
    contextualHelpCombo_->addItem(PluginDisplayNames::Settings::kHide, kHide);

    using namespace PluginIDs::Settings::GettingStartedAutoOpen;
    gettingStartedAutoOpenCombo_->addItem(PluginDisplayNames::Settings::kShowWhenIncomplete,
                                          kShowWhenIncomplete);
    gettingStartedAutoOpenCombo_->addItem(PluginDisplayNames::Settings::kNeverAtLaunch,
                                          kNeverAtLaunch);

    using namespace PluginIDs::Settings::Matrix1000PatchesNamesMode;
    matrix1000PatchesCombo_->addItem(PluginDisplayNames::Settings::kDisplayMusicalNames,
                                     kDisplayMusicalNames);
    matrix1000PatchesCombo_->addItem(PluginDisplayNames::Settings::kDisplayHardwareNames,
                                     kDisplayHardwareNames);

    using namespace PluginIDs::Settings::ComputerPatchesNamesPolicy;
    computerPatchesCombo_->addItem(PluginDisplayNames::Settings::kDisplaySysexNames, kDisplaySysexNames);
    computerPatchesCombo_->addItem(PluginDisplayNames::Settings::kDisplayFileNames, kDisplayFileNames);
    computerPatchesCombo_->addItem(PluginDisplayNames::Settings::kAskOncePerLoad, kAskOncePerLoad);

    using namespace PluginIDs::Settings::UnsavedStatePolicy;
    unsavedStateCombo_->addItem(PluginDisplayNames::Settings::kAlwaysWarn, kAlwaysWarn);
    unsavedStateCombo_->addItem(PluginDisplayNames::Settings::kNeverWarn, kNeverWarn);

    deleteWarningCombo_->addItem(PluginDisplayNames::Settings::kAlwaysWarn,
                                 PluginIDs::Settings::DeleteWarningPolicy::kAlwaysWarn);
    deleteWarningCombo_->addItem(PluginDisplayNames::Settings::kNeverWarn,
                                 PluginIDs::Settings::DeleteWarningPolicy::kNeverWarn);

    unsavedMutationsCombo_->addItem(PluginDisplayNames::Settings::kAlwaysWarn,
                                    PluginIDs::Settings::UnsavedMutationsPolicy::kAlwaysWarn);
    unsavedMutationsCombo_->addItem(PluginDisplayNames::Settings::kNeverWarn,
                                    PluginIDs::Settings::UnsavedMutationsPolicy::kNeverWarn);

    using namespace PluginIDs::Settings::DiagnosticLogging;
    diagnosticLoggingCombo_->addItem(PluginDisplayNames::Settings::kOff, kOff);
    diagnosticLoggingCombo_->addItem(PluginDisplayNames::Settings::kOn, kOn);

    using namespace PluginIDs::Settings::PresenceCheck;
    presenceCheckCombo_->addItem(PluginDisplayNames::Settings::kPresenceCheckOnceOnConnect,
                                 kOnceOnConnect);
    presenceCheckCombo_->addItem(PluginDisplayNames::Settings::kPresenceCheckEvery5s, kEvery5s);
    presenceCheckCombo_->addItem(PluginDisplayNames::Settings::kPresenceCheckEvery15s, kEvery15s);
    presenceCheckCombo_->addItem(PluginDisplayNames::Settings::kPresenceCheckEvery30s, kEvery30s);
}

void SettingsPanel::applyComboPopupLooks(TSS::ISkin& skin)
{
    const auto popupLook = TSS::popupMenuLookForZone(skin, TSS::SkinZone::kModales);
    uiScaleCombo_->setPopupMenuLook(popupLook);
    skinCombo_->setPopupMenuLook(popupLook);
    infoMessageCombo_->setPopupMenuLook(popupLook);
    contextualHelpCombo_->setPopupMenuLook(popupLook);
    gettingStartedAutoOpenCombo_->setPopupMenuLook(popupLook);
    presenceCheckCombo_->setPopupMenuLook(popupLook);
    epromTypeCombo_->setPopupMenuLook(popupLook);
    matrix1000PatchesCombo_->setPopupMenuLook(popupLook);
    computerPatchesCombo_->setPopupMenuLook(popupLook);
    unsavedStateCombo_->setPopupMenuLook(popupLook);
    deleteWarningCombo_->setPopupMenuLook(popupLook);
    unsavedMutationsCombo_->setPopupMenuLook(popupLook);
    diagnosticLoggingCombo_->setPopupMenuLook(popupLook);
}

void SettingsPanel::applyChildLooks(TSS::ISkin& skin)
{
    const auto labelLook = TSS::labelLookFromSkin(skin);
    const auto comboLook = TSS::comboBoxLookForZone(skin, TSS::SkinZone::kModales);
    const auto buttonLook = TSS::buttonLookFromSkin(skin);
    const auto styleRow = [&](TSS::Label& label, TSS::ComboBox& combo)
    {
        label.setLook(labelLook);
        combo.setLook(comboLook);
    };

    styleRow(*uiScaleLabel_, *uiScaleCombo_);
    styleRow(*skinLabel_, *skinCombo_);
    styleRow(*infoMessageLabel_, *infoMessageCombo_);
    styleRow(*contextualHelpLabel_, *contextualHelpCombo_);
    setupWizardLabel_->setLook(labelLook);
    gettingStartedAutoOpenCombo_->setLook(comboLook);
    runSetupAgainButton_->setLook(buttonLook);

    deviceLabel_->setLook(labelLook);
    if (deviceValueField_ != nullptr)
        deviceValueField_->setSkin(skin);
    styleRow(*presenceCheckLabel_, *presenceCheckCombo_);
    hardwareLatencyLabel_->setLook(labelLook);
    hardwareLatencySlider_->setLook(TSS::sliderLookForZone(skin, TSS::SkinZone::kModales));
    styleRow(*epromTypeLabel_, *epromTypeCombo_);

    styleRow(*matrix1000PatchesLabel_, *matrix1000PatchesCombo_);
    styleRow(*computerPatchesLabel_, *computerPatchesCombo_);
    styleRow(*unsavedStateLabel_, *unsavedStateCombo_);
    patchInitTemplateLabel_->setLook(labelLook);
    patchSaveAsInitButton_->setLook(buttonLook);
    patchDeleteInitButton_->setLook(buttonLook);

    styleRow(*deleteWarningLabel_, *deleteWarningCombo_);
    styleRow(*unsavedMutationsLabel_, *unsavedMutationsCombo_);
    defragHistoryLabel_->setLook(labelLook);
    defragHistoryButton_->setLook(buttonLook);

    masterUtilityLabel_->setLook(labelLook);
    masterLoadButton_->setLook(buttonLook);
    masterSaveAsButton_->setLook(buttonLook);
    masterInitButton_->setLook(buttonLook);
    masterInitTemplateLabel_->setLook(labelLook);
    masterSaveAsInitButton_->setLook(buttonLook);
    masterDeleteInitButton_->setLook(buttonLook);

    styleRow(*diagnosticLoggingLabel_, *diagnosticLoggingCombo_);
    openLogFolderButton_->setLook(buttonLook);

    applyComboPopupLooks(skin);
}

void SettingsPanel::layoutButtonOnlyRow(juce::Rectangle<int>& bounds,
                                        const RowLayoutMetrics& metrics,
                                        TSS::Button& button,
                                        int buttonWidth)
{
    auto row = bounds.removeFromTop(metrics.controlHeight);
    button.setBounds(row.getX() + metrics.labelWidth, row.getY(), buttonWidth, metrics.controlHeight);
    button.setUiScale(uiScale_);
    bounds.removeFromTop(metrics.rowGap);
}

void SettingsPanel::layoutInterfaceSection(juce::Rectangle<int>& bounds, const RowLayoutMetrics& metrics)
{
    layoutLabeledControlRow(bounds,
                            metrics,
                            LabeledControlRowArgs{ uiScaleLabel_.get(),
                                                   uiScaleCombo_.get(),
                                                   metrics.comboWidth });
    layoutLabeledControlRow(bounds,
                            metrics,
                            LabeledControlRowArgs{ skinLabel_.get(),
                                                   skinCombo_.get(),
                                                   metrics.comboWidth });
    layoutLabeledControlRow(bounds,
                            metrics,
                            LabeledControlRowArgs{ infoMessageLabel_.get(),
                                                   infoMessageCombo_.get(),
                                                   metrics.comboWidth });
    layoutLabeledControlRow(bounds,
                            metrics,
                            LabeledControlRowArgs{ contextualHelpLabel_.get(),
                                                   contextualHelpCombo_.get(),
                                                   metrics.comboWidth });
}

void SettingsPanel::layoutGettingStartedSection(juce::Rectangle<int>& bounds,
                                                const RowLayoutMetrics& metrics)
{
    layoutLabeledControlRow(bounds,
                            metrics,
                            LabeledControlRowArgs{ setupWizardLabel_.get(),
                                                   gettingStartedAutoOpenCombo_.get(),
                                                   metrics.comboWidth });
    layoutButtonOnlyRow(bounds, metrics, *runSetupAgainButton_, metrics.comboWidth);
}

void SettingsPanel::setInterfaceSectionVisible(bool visible)
{
    uiScaleLabel_->setVisible(visible);
    uiScaleCombo_->setVisible(visible);
    skinLabel_->setVisible(visible);
    skinCombo_->setVisible(visible);
    infoMessageLabel_->setVisible(visible);
    infoMessageCombo_->setVisible(visible);
    contextualHelpLabel_->setVisible(visible);
    contextualHelpCombo_->setVisible(visible);
}

void SettingsPanel::setGettingStartedSectionVisible(bool visible)
{
    setupWizardLabel_->setVisible(visible);
    gettingStartedAutoOpenCombo_->setVisible(visible);
    runSetupAgainButton_->setVisible(visible);
}

void SettingsPanel::setSupportSectionVisible(bool visible)
{
    diagnosticLoggingLabel_->setVisible(visible);
    diagnosticLoggingCombo_->setVisible(visible);
    openLogFolderButton_->setVisible(visible);
}

void SettingsPanel::setMidiAndDeviceSectionVisible(bool showMidiAndDevice, bool showLatency)
{
    deviceLabel_->setVisible(showMidiAndDevice);
    if (deviceValueField_ != nullptr)
        deviceValueField_->setVisible(showMidiAndDevice);
    presenceCheckLabel_->setVisible(showMidiAndDevice);
    presenceCheckCombo_->setVisible(showMidiAndDevice);
    hardwareLatencyLabel_->setVisible(showLatency);
    hardwareLatencySlider_->setVisible(showLatency);
    epromTypeLabel_->setVisible(showMidiAndDevice);
    epromTypeCombo_->setVisible(showMidiAndDevice);
}

void SettingsPanel::setPatchSectionVisible(bool visible)
{
    matrix1000PatchesLabel_->setVisible(visible);
    matrix1000PatchesCombo_->setVisible(visible);
    computerPatchesLabel_->setVisible(visible);
    computerPatchesCombo_->setVisible(visible);
    unsavedStateLabel_->setVisible(visible);
    unsavedStateCombo_->setVisible(visible);
    patchInitTemplateLabel_->setVisible(visible);
    patchSaveAsInitButton_->setVisible(visible);
    patchDeleteInitButton_->setVisible(visible);
}

void SettingsPanel::setPatchMutatorSectionVisible(bool visible)
{
    deleteWarningLabel_->setVisible(visible);
    deleteWarningCombo_->setVisible(visible);
    unsavedMutationsLabel_->setVisible(visible);
    unsavedMutationsCombo_->setVisible(visible);
    defragHistoryLabel_->setVisible(visible);
    defragHistoryButton_->setVisible(visible);
}

void SettingsPanel::setMasterSectionVisible(bool visible)
{
    masterUtilityLabel_->setVisible(visible);
    masterLoadButton_->setVisible(visible);
    masterSaveAsButton_->setVisible(visible);
    masterInitButton_->setVisible(visible);
    masterInitTemplateLabel_->setVisible(visible);
    masterSaveAsInitButton_->setVisible(visible);
    masterDeleteInitButton_->setVisible(visible);
}

void SettingsPanel::layoutSupportSection(juce::Rectangle<int>& bounds, const RowLayoutMetrics& metrics)
{
    layoutLabeledControlRow(bounds,
                            metrics,
                            LabeledControlRowArgs{ diagnosticLoggingLabel_.get(),
                                                   diagnosticLoggingCombo_.get(),
                                                   metrics.comboWidth });
    layoutButtonOnlyRow(bounds, metrics, *openLogFolderButton_, metrics.comboWidth);
}
