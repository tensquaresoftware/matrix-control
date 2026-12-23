#include "SettingsPanel.h"

#include "Shared/Definitions/PluginDisplayNames.h"

void SettingsPanel::setMasterSectionVisible(bool visible)
{
    masterUtilityLabel_->setVisible(visible);
    masterLoadButton_->setVisible(visible);
    masterSaveAsButton_->setVisible(visible);
    masterInitButton_->setVisible(visible);
    masterInitTemplateLabel_->setVisible(visible);
    masterSaveAsInitButton_->setVisible(visible);
    masterDeleteInitButton_->setVisible(visible);
    masterLoadFailureRow_->setVisible(visible && masterLoadFailureVisible_);
}

void SettingsPanel::showMasterLoadFailure()
{
    showMasterStatus(true, PluginDisplayNames::Settings::FooterMessages::kMasterLoadFailed);
}

void SettingsPanel::showMasterStatus(bool warning, const juce::String& message)
{
    if (masterLoadFailureRow_ != nullptr)
        masterLoadFailureRow_->setStatus(warning, message);

    masterLoadFailureVisible_ = message.isNotEmpty();
    updatePageVisibility();
    resized();
}

void SettingsPanel::setOnMasterStatusDismiss(std::function<void()> callback)
{
    onMasterStatusDismiss_ = std::move(callback);
}

void SettingsPanel::clearMasterLoadFailure()
{
    if (! masterLoadFailureVisible_)
        return;

    masterLoadFailureVisible_ = false;
    updatePageVisibility();
    resized();
}
