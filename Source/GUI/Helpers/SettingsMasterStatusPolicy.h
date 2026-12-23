#pragma once

#include <juce_core/juce_core.h>

#include "Shared/Definitions/PluginDisplayNames.h"

namespace TSS
{
    inline constexpr const char* kSettingsMasterInitFileName = "MasterInit.syx";

    /** True when SETTINGS MASTER may mirror this footer result. */
    inline bool isSettingsMasterStatusMessage(const juce::String& message)
    {
        if (message.isEmpty())
            return false;

        namespace Footer = PluginDisplayNames::Settings::FooterMessages;

        if (message.startsWith("MASTER"))
            return true;

        if (message == Footer::kDropRejectedNotMaster
            || message == Footer::kDropRejectedMasterMulti
            || message == Footer::kMasterInitTemplateWriteFailed
            || message == Footer::kMasterInitTemplateDeleteFailed)
            return true;

        if (! message.startsWith(kSettingsMasterInitFileName))
            return false;

        return message.contains(" not found - using built-in defaults.")
            || message.contains(" is invalid - using built-in defaults.");
    }
}
