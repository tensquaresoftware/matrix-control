#pragma once

#include <functional>
#include <memory>

#include <juce_gui_basics/juce_gui_basics.h>

#include "Core/Services/DeviceSetupDeviceRow.h"
#include "GUI/Helpers/ContextualHelpBinder.h"
#include "GUI/Widgets/Button.h"
#include "GUI/Widgets/ComboBox.h"
#include "GUI/Widgets/Label.h"
#include "GUI/Widgets/ReadOnlyValueField.h"
#include "GUI/Widgets/Slider.h"
#include "GUI/Settings/MasterLoadFailureRow.h"
#include "GUI/Settings/SettingsAudioPage.h"
#include "GUI/Settings/SettingsMidiPage.h"
#include "GUI/Settings/SettingsShellMetrics.h"
#include "Shared/Definitions/MatrixDeviceTypes.h"

namespace TSS
{
    class ISkin;
}

class SettingsPanel : public juce::Component,
                      private juce::Timer
{
public:
    static constexpr int kDesignWidth = SettingsShellMetrics::kContentWidth;

    struct LiveDeviceStatus
    {
        bool deviceDetected = false;
        bool deviceMidiUnresponsive = false;
        MatrixDeviceTypes::Type deviceType = MatrixDeviceTypes::Type::kUnknown;
        juce::String deviceVersion;
    };

    SettingsPanel(TSS::ISkin& skin, bool isPluginMode);
    ~SettingsPanel() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void setSkin(TSS::ISkin& skin);
    void setUiScale(float uiScale);
    void setPluginMode(bool isPluginMode);
    void setDeviceType(MatrixDeviceTypes::Type deviceType);
    void setActiveTab(int tabId);
    int getActiveTab() const noexcept { return activeTabId_; }

    void attachAudioPage(SettingsAudioPage::Config config);
    SettingsAudioPage* getAudioPage() const noexcept { return audioPage_.get(); }

    void attachMidiPage(SettingsMidiPage::Config config);
    SettingsMidiPage* getMidiPage() const noexcept { return midiPage_.get(); }

    /** Refresh DEVICE read-only strip (Inquiry / port readiness). */
    void updateLiveDeviceStatus(const LiveDeviceStatus& status);

    /** Re-evaluate DEVICE row after MIDI cabling changes (ports already applied). */
    void refreshDeviceRow();

    /** Fired when the DEVICE searching window starts and Inquiry should be kicked. */
    void setOnSearchingWindowStarted(std::function<void()> callback);

    /** Stop DEVICE searching animation when Settings closes. */
    void stopLiveTimers();

    TSS::Slider& getHardwareLatencySlider() { return *hardwareLatencySlider_; }
    TSS::ComboBox& getPresenceCheckCombo() { return *presenceCheckCombo_; }
    TSS::ComboBox& getEpromTypeCombo() { return *epromTypeCombo_; }

    /** Bind PRESENCE CHECK label/combo HELP to the main footer (Settings is not under MainComponent). */
    void registerPresenceCheckContextualHelp(TSS::ContextualHelpBinder::FooterResolver resolveFooter);
    TSS::ComboBox& getMatrix1000PatchesCombo() { return *matrix1000PatchesCombo_; }
    TSS::ComboBox& getComputerPatchesCombo() { return *computerPatchesCombo_; }
    TSS::ComboBox& getUiScaleCombo() { return *uiScaleCombo_; }
    TSS::ComboBox& getSkinCombo() { return *skinCombo_; }
    TSS::ComboBox& getInfoMessageCombo() { return *infoMessageCombo_; }
    TSS::ComboBox& getContextualHelpCombo() { return *contextualHelpCombo_; }
    TSS::ComboBox& getGettingStartedAutoOpenCombo() { return *gettingStartedAutoOpenCombo_; }
    TSS::Button& getRunSetupAgainButton() { return *runSetupAgainButton_; }
    TSS::ComboBox& getUnsavedStateCombo() { return *unsavedStateCombo_; }
    TSS::ComboBox& getDeleteWarningCombo() { return *deleteWarningCombo_; }
    TSS::ComboBox& getUnsavedMutationsCombo() { return *unsavedMutationsCombo_; }
    TSS::ComboBox& getDiagnosticLoggingCombo() { return *diagnosticLoggingCombo_; }
    TSS::Button& getOpenLogFolderButton() { return *openLogFolderButton_; }

    TSS::Button& getPatchSaveAsInitButton() { return *patchSaveAsInitButton_; }
    TSS::Button& getPatchDeleteInitButton() { return *patchDeleteInitButton_; }
    TSS::Button& getDefragHistoryButton() { return *defragHistoryButton_; }
    TSS::Button& getMasterLoadButton() { return *masterLoadButton_; }
    TSS::Button& getMasterSaveAsButton() { return *masterSaveAsButton_; }
    TSS::Button& getMasterInitButton() { return *masterInitButton_; }
    TSS::Button& getMasterSaveAsInitButton() { return *masterSaveAsInitButton_; }
    TSS::Button& getMasterDeleteInitButton() { return *masterDeleteInitButton_; }

    void refreshInitTemplateDeleteEnablement(bool patchInitExists, bool masterInitExists);
    void showMasterLoadFailure();
    void showMasterStatus(bool warning, const juce::String& message);
    void clearMasterLoadFailure();
    void setOnMasterStatusDismiss(std::function<void()> callback);
    bool isMasterStatusVisible() const { return masterLoadFailureVisible_; }
    void refreshDefragHistoryEnablement(bool hasMutationHistory);

    /** Rebuild EPROM TYPE items for the current device family; returns selected id after coerce.
        popupMarkerItemId marks Inquiry suggestion in the open list only (0 = none). */
    int refreshEpromTypeItems(int preferredSelectedId, int popupMarkerItemId = 0);

private:
    struct RowLayoutMetrics
    {
        int rowGap = 0;
        int labelWidth = 0;
        int sliderWidth = 0;
        int controlHeight = 0;
        int comboWidth = 0;
        int buttonGap = 0;
        int utilityLoadWidth = 0;
        int utilitySaveAsWidth = 0;
        int utilityInitWidth = 0;
        int saveAsInitWidth = 0;
        int deleteInitWidth = 0;
        int defragButtonWidth = 0;
    };

    struct LabeledControlRowArgs
    {
        TSS::Label* label = nullptr;
        juce::Component* control = nullptr;
        int controlWidth = 0;
    };

    void setupInterfaceSection(TSS::ISkin& skin);
    void setupGettingStartedSection(TSS::ISkin& skin);
    void setupDeviceSection(TSS::ISkin& skin);
    void setupPatchSection(TSS::ISkin& skin);
    void setupPatchMutatorSection(TSS::ISkin& skin);
    void setupMasterSection(TSS::ISkin& skin);
    void setupSupportSection(TSS::ISkin& skin);
    void populateComboItems();
    void populateAppearanceComboItems();
    void applyComboPopupLooks(TSS::ISkin& skin);
    void applyChildLooks(TSS::ISkin& skin);

    std::unique_ptr<TSS::Label> makeLabel(TSS::ISkin& skin, int width, const juce::String& text);
    std::unique_ptr<TSS::ComboBox> makeCombo(TSS::ISkin& skin, int width);
    std::unique_ptr<TSS::Button> makeButton(TSS::ISkin& skin, int width, const juce::String& text);

    void updatePageVisibility();
    void setInterfaceSectionVisible(bool visible);
    void setGettingStartedSectionVisible(bool visible);
    void setSupportSectionVisible(bool visible);
    void setMidiAndDeviceSectionVisible(bool showMidiAndDevice, bool showLatency);
    void setPatchSectionVisible(bool visible);
    void setPatchMutatorSectionVisible(bool visible);
    void setMasterSectionVisible(bool visible);
    void layoutContent(juce::Rectangle<int> bounds);
    void layoutInterfaceSection(juce::Rectangle<int>& bounds, const RowLayoutMetrics& metrics);
    void layoutGettingStartedSection(juce::Rectangle<int>& bounds, const RowLayoutMetrics& metrics);
    void layoutMidiAndDeviceSection(juce::Rectangle<int>& bounds, const RowLayoutMetrics& metrics);
    void layoutAudioSection(juce::Rectangle<int>& bounds);
    void layoutPatchSection(juce::Rectangle<int>& bounds, const RowLayoutMetrics& metrics);
    void layoutPatchMutatorSection(juce::Rectangle<int>& bounds, const RowLayoutMetrics& metrics);
    void layoutMasterSection(juce::Rectangle<int>& bounds, const RowLayoutMetrics& metrics);
    void layoutSupportSection(juce::Rectangle<int>& bounds, const RowLayoutMetrics& metrics);
    void layoutLabeledControlRow(juce::Rectangle<int>& bounds,
                                 const RowLayoutMetrics& metrics,
                                 const LabeledControlRowArgs& args);
    struct ButtonRowLayoutArgs
    {
        TSS::Label* label = nullptr;
        std::initializer_list<TSS::Button*> buttons;
        std::initializer_list<int> buttonWidths;
    };

    void layoutButtonRow(juce::Rectangle<int>& bounds,
                         const RowLayoutMetrics& metrics,
                         const ButtonRowLayoutArgs& args);
    void layoutButtonOnlyRow(juce::Rectangle<int>& bounds,
                             const RowLayoutMetrics& metrics,
                             TSS::Button& button,
                             int buttonWidth);

    void timerCallback() override;
    void recomputeDeviceRow();
    void applySearchingWindowUpdate(const Core::DeviceSetupSearchingWindowUpdate& update);
    void refreshDeviceValueField();
    void syncDeviceAnimationTimer();

    inline constexpr static int kSearchingDotsIntervalMs_ = 450;
    inline constexpr static int kPadding_ = SettingsShellMetrics::kPadding;
    inline constexpr static int kRowGap_ = 8;
    inline constexpr static int kControlHeight_ = 20;
    inline constexpr static int kLabelWidth_ = SettingsShellMetrics::kLabelWidth;
    inline constexpr static int kComboWidth_ = SettingsShellMetrics::kControlColumnWidth;
    inline constexpr static int kSliderWidth_ = 72;
    inline constexpr static int kButtonGap_ = 4;
    inline constexpr static int kUtilityLoadWidth_ = 44;
    inline constexpr static int kUtilitySaveAsWidth_ = 44;
    inline constexpr static int kUtilityInitWidth_ = 44;
    inline constexpr static int kSaveAsInitWidth_ = 68;
    inline constexpr static int kDeleteInitWidth_ = 68;
    inline constexpr static int kDefragButtonWidth_ = 68;
    inline constexpr static int kContentWidth_ = kLabelWidth_ + kComboWidth_;
    static_assert(kDesignWidth == kContentWidth_ + kPadding_ * 2);
    static_assert(kUtilityLoadWidth_ + kButtonGap_ + kUtilitySaveAsWidth_ + kButtonGap_
                      + kUtilityInitWidth_
                  <= kComboWidth_);
    static_assert(kSaveAsInitWidth_ + kButtonGap_ + kDeleteInitWidth_ <= kComboWidth_);
    static_assert(kDefragButtonWidth_ <= kComboWidth_);

    TSS::ISkin* skin_;
    float uiScale_ = 1.0f;
    bool isPluginMode_ = false;
    int activeTabId_ = 1;
    MatrixDeviceTypes::Type deviceType_ = MatrixDeviceTypes::Type::kUnknown;
    LiveDeviceStatus liveStatus_ {};
    Core::DeviceSetupSearchingWindowState searchingWindow_ {};
    Core::DeviceSetupDeviceRowView deviceRowView_ {};
    int searchingDotFrame_ = 0;
    std::function<void()> onSearchingWindowStarted_;

    std::unique_ptr<TSS::Label> uiScaleLabel_;
    std::unique_ptr<TSS::ComboBox> uiScaleCombo_;
    std::unique_ptr<TSS::Label> skinLabel_;
    std::unique_ptr<TSS::ComboBox> skinCombo_;
    std::unique_ptr<TSS::Label> infoMessageLabel_;
    std::unique_ptr<TSS::ComboBox> infoMessageCombo_;
    std::unique_ptr<TSS::Label> contextualHelpLabel_;
    std::unique_ptr<TSS::ComboBox> contextualHelpCombo_;
    std::unique_ptr<TSS::Label> setupWizardLabel_;
    std::unique_ptr<TSS::ComboBox> gettingStartedAutoOpenCombo_;
    std::unique_ptr<TSS::Button> runSetupAgainButton_;

    std::unique_ptr<TSS::Label> deviceLabel_;
    std::unique_ptr<TSS::ReadOnlyValueField> deviceValueField_;
    std::unique_ptr<TSS::Label> presenceCheckLabel_;
    std::unique_ptr<TSS::ComboBox> presenceCheckCombo_;
    std::unique_ptr<TSS::Label> hardwareLatencyLabel_;
    std::unique_ptr<TSS::Slider> hardwareLatencySlider_;
    std::unique_ptr<TSS::Label> epromTypeLabel_;
    std::unique_ptr<TSS::ComboBox> epromTypeCombo_;
    std::unique_ptr<TSS::ContextualHelpBinder> contextualHelpBinder_;

    std::unique_ptr<TSS::Label> matrix1000PatchesLabel_;
    std::unique_ptr<TSS::ComboBox> matrix1000PatchesCombo_;
    std::unique_ptr<TSS::Label> computerPatchesLabel_;
    std::unique_ptr<TSS::ComboBox> computerPatchesCombo_;
    std::unique_ptr<TSS::Label> unsavedStateLabel_;
    std::unique_ptr<TSS::ComboBox> unsavedStateCombo_;
    std::unique_ptr<TSS::Label> patchInitTemplateLabel_;
    std::unique_ptr<TSS::Button> patchSaveAsInitButton_;
    std::unique_ptr<TSS::Button> patchDeleteInitButton_;

    std::unique_ptr<TSS::Label> deleteWarningLabel_;
    std::unique_ptr<TSS::ComboBox> deleteWarningCombo_;
    std::unique_ptr<TSS::Label> unsavedMutationsLabel_;
    std::unique_ptr<TSS::ComboBox> unsavedMutationsCombo_;
    std::unique_ptr<TSS::Label> defragHistoryLabel_;
    std::unique_ptr<TSS::Button> defragHistoryButton_;

    std::unique_ptr<TSS::Label> masterUtilityLabel_;
    std::unique_ptr<TSS::Button> masterLoadButton_;
    std::unique_ptr<TSS::Button> masterSaveAsButton_;
    std::unique_ptr<TSS::Button> masterInitButton_;
    std::unique_ptr<TSS::Label> masterInitTemplateLabel_;
    std::unique_ptr<TSS::Button> masterSaveAsInitButton_;
    std::unique_ptr<TSS::Button> masterDeleteInitButton_;
    std::unique_ptr<MasterLoadFailureRow> masterLoadFailureRow_;
    bool masterLoadFailureVisible_ = false;
    std::function<void()> onMasterStatusDismiss_;

    std::unique_ptr<TSS::Label> diagnosticLoggingLabel_;
    std::unique_ptr<TSS::ComboBox> diagnosticLoggingCombo_;
    std::unique_ptr<TSS::Button> openLogFolderButton_;

    std::unique_ptr<SettingsMidiPage> midiPage_;
    std::unique_ptr<SettingsAudioPage> audioPage_;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SettingsPanel)
};
