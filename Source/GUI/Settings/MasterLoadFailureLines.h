#pragma once

#include <juce_graphics/juce_graphics.h>

#include "GUI/Helpers/TextFitHelpers.h"

namespace TSS
{
    inline juce::StringArray masterSettingsLogicalLines(const juce::String& message)
    {
        juce::StringArray logical;
        const int paren = message.indexOf(" (");
        if (paren >= 0)
        {
            logical.add(message.substring(0, paren));
            logical.add(message.substring(paren + 1));
            return logical;
        }

        logical.add(message);
        return logical;
    }

    inline juce::StringArray wrapMasterSettingsPart(const juce::String& part,
                                                    const juce::Font& font,
                                                    float maxWidth)
    {
        juce::StringArray lines;
        if (maxWidth <= 0.0f
            || TextFitHelpers::measureWidth(font, part) <= maxWidth)
        {
            lines.add(part);
            return lines;
        }

        juce::String current;
        for (const auto& word : juce::StringArray::fromTokens(part, " ", {}))
        {
            const auto candidate = current.isEmpty() ? word : current + " " + word;
            if (TextFitHelpers::measureWidth(font, candidate) <= maxWidth)
            {
                current = candidate;
                continue;
            }

            if (current.isNotEmpty())
                lines.add(current);
            current = word;
        }

        if (current.isNotEmpty())
            lines.add(current);

        return lines;
    }

    inline juce::StringArray masterSettingsModalLines(const juce::String& message,
                                                      const juce::Font& font,
                                                      int messageWidth)
    {
        juce::StringArray lines;
        const float maxWidth = static_cast<float>(juce::jmax(0, messageWidth));

        for (const auto& part : masterSettingsLogicalLines(message))
            lines.addArray(wrapMasterSettingsPart(part, font, maxWidth));

        return lines;
    }

    inline int masterSettingsPreferredHeight(int lineCount, int controlHeight)
    {
        return juce::jmax(1, lineCount) * controlHeight;
    }

    inline int masterSettingsBadgeHeight(int controlHeight, int rowHeight)
    {
        return controlHeight > 0 ? controlHeight : rowHeight;
    }
}
