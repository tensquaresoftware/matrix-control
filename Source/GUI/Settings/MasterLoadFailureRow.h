#pragma once

#include <functional>

#include <juce_gui_basics/juce_gui_basics.h>

#include "GUI/Helpers/FooterSeverityBadge.h"

namespace TSS
{
    class ISkin;
}

/** MASTER tab status row: severity badge on the left, result text on the right. */
class MasterLoadFailureRow : public juce::Component
{
public:
    explicit MasterLoadFailureRow(TSS::ISkin& skin);

    void setSkin(TSS::ISkin& skin);
    void setUiScale(float uiScale);
    void setLabelColumnWidth(int width);
    void setOnDismiss(std::function<void()> callback);
    void setStatus(bool warning, const juce::String& message);

    void paint(juce::Graphics& g) override;
    void mouseUp(const juce::MouseEvent& event) override;
    void mouseMove(const juce::MouseEvent& event) override;
    void mouseExit(const juce::MouseEvent& event) override;

private:
    struct BadgeChrome
    {
        TSS::StickySeverityBadgeMetrics metrics {};
        juce::Rectangle<int> badge;
        juce::Rectangle<int> close;
    };

    juce::Rectangle<int> badgeBounds() const;
    BadgeChrome badgeChrome() const;
    juce::Rectangle<int> closeBounds() const;

    TSS::ISkin* skin_ = nullptr;
    float uiScale_ = 1.0f;
    int labelColumnWidth_ = 0;
    bool warning_ = true;
    bool closeHovered_ = false;
    juce::String message_;
    std::function<void()> onDismiss_;
};
