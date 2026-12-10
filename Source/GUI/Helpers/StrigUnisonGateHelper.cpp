#include "StrigUnisonGateHelper.h"

#include "GUI/Widgets/ComboBox.h"
#include "Shared/Definitions/PluginIDs.h"
#include "Shared/Helpers/UnisonKeyboardModePolicy.h"

namespace TSS::StrigUnisonGateHelper
{
    namespace
    {
        int itemIdForChoiceIndex(int choiceIndex) noexcept
        {
            return choiceIndex + 1;
        }

        void setStrigItemEnabled(ComboBox& combo, int strigChoiceIndex, bool enabled)
        {
            const int itemId = itemIdForChoiceIndex(strigChoiceIndex);
            if (combo.getNumItems() <= strigChoiceIndex)
                return;

            combo.setItemEnabled(itemId, enabled);
            // Closed-face paint uses isItemEnabled(selectedId) for label greying; force a redraw.
            combo.repaint();
        }
    }

    bool isKeyboardModeUnison(const juce::AudioProcessorValueTreeState& apvts)
    {
        const auto* keyboardModeParam = apvts.getParameter(
            PluginIDs::PatchEditSection::RampPortamentoModule::ParameterWidgets::kPortamentoKeyboardMode);
        const auto* choiceParam = dynamic_cast<const juce::AudioParameterChoice*>(keyboardModeParam);
        return choiceParam != nullptr
            && UnisonKeyboardModePolicy::isUnisonKeyboardModeIndex(choiceParam->getIndex());
    }

    void refreshTriggerParameter(const TriggerRefreshRequest& request)
    {
        const auto* keyboardModeParam = request.apvts.getParameter(
            PluginIDs::PatchEditSection::RampPortamentoModule::ParameterWidgets::kPortamentoKeyboardMode);
        const auto* choiceParam = dynamic_cast<const juce::AudioParameterChoice*>(keyboardModeParam);
        const int keyboardModeIndex = choiceParam != nullptr ? choiceParam->getIndex() : -1;
        const bool strigAllowed = UnisonKeyboardModePolicy::isStrigAllowed(keyboardModeIndex);

        if (request.combo != nullptr)
            setStrigItemEnabled(*request.combo, request.strigChoiceIndex, strigAllowed);
    }

    KeyboardModeChangeListener::KeyboardModeChangeListener(
        juce::AudioProcessorValueTreeState& apvts,
        std::function<void()> onKeyboardModeChanged)
        : apvts_(apvts)
        , onKeyboardModeChanged_(std::move(onKeyboardModeChanged))
    {
        apvts_.addParameterListener(
            PluginIDs::PatchEditSection::RampPortamentoModule::ParameterWidgets::kPortamentoKeyboardMode,
            this);
    }

    KeyboardModeChangeListener::~KeyboardModeChangeListener()
    {
        apvts_.removeParameterListener(
            PluginIDs::PatchEditSection::RampPortamentoModule::ParameterWidgets::kPortamentoKeyboardMode,
            this);
    }

    void KeyboardModeChangeListener::parameterChanged(const juce::String&, float)
    {
        if (onKeyboardModeChanged_)
            onKeyboardModeChanged_();
    }
}
