#include "MasterLoadFailureRow.h"

#include "GUI/Helpers/FooterSeverityBadge.h"
#include "GUI/Helpers/TextFitHelpers.h"
#include "GUI/Layout/ScaledLayout.h"
#include "GUI/Skins/ISkin.h"
#include "Shared/Definitions/PluginDisplayNames.h"

using TSS::SkinColourProperty;
using TSS::SkinColourState;
using TSS::SkinObjectType;

MasterLoadFailureRow::MasterLoadFailureRow(TSS::ISkin& skin)
    : skin_(&skin)
{
    setInterceptsMouseClicks(true, false);
}

void MasterLoadFailureRow::setSkin(TSS::ISkin& skin)
{
    skin_ = &skin;
    repaint();
}

void MasterLoadFailureRow::setUiScale(float uiScale)
{
    uiScale_ = uiScale;
    repaint();
}

void MasterLoadFailureRow::setLabelColumnWidth(int width)
{
    labelColumnWidth_ = width;
    repaint();
}

void MasterLoadFailureRow::setOnDismiss(std::function<void()> callback)
{
    onDismiss_ = std::move(callback);
}

void MasterLoadFailureRow::setStatus(bool warning, const juce::String& message)
{
    warning_ = warning;
    message_ = message;
    repaint();
}

juce::Rectangle<int> MasterLoadFailureRow::badgeBounds() const
{
    return getLocalBounds().withWidth(juce::jmax(0, labelColumnWidth_));
}

MasterLoadFailureRow::BadgeChrome MasterLoadFailureRow::badgeChrome() const
{
    BadgeChrome chrome;
    if (skin_ == nullptr)
        return chrome;

    const auto font = skin_->getBaseFont().withHeight(skin_->getBaseFont().getHeight() * uiScale_);
    const auto badgeFont = skin_->getBaseFontBold().withHeight(font.getHeight());
    const auto label = juce::String(warning_
                                        ? PluginDisplayNames::FooterPanel::kSeverityWarningPrefix
                                        : PluginDisplayNames::FooterPanel::kSeverityInfoPrefix);
    chrome.metrics = {
        getHeight(),
        TSS::stickySeveritySeparatorThickness(uiScale_),
        juce::roundToInt(juce::GlyphArrangement::getStringWidth(badgeFont, label)),
        TSS::ScaledLayout::scaledInt(4.0f, uiScale_),
        getHeight()
    };
    chrome.badge = TSS::stickySeverityBadgeBounds(badgeBounds(), chrome.metrics);
    chrome.close = TSS::stickySeverityCloseSquareBounds(chrome.badge, chrome.metrics);
    return chrome;
}

juce::Rectangle<int> MasterLoadFailureRow::closeBounds() const
{
    return badgeChrome().close;
}

void MasterLoadFailureRow::paint(juce::Graphics& g)
{
    jassert(skin_ != nullptr);

    const auto severityColour = skin_->getColour(
        SkinObjectType::kFooterMessage,
        SkinColourProperty::kText,
        warning_ ? SkinColourState::kWarning : SkinColourState::kInfo);
    const auto badgeText = skin_->getColour(SkinObjectType::kFooterPanel,
                                            SkinColourProperty::kBackground);
    const auto font = skin_->getBaseFont().withHeight(skin_->getBaseFont().getHeight() * uiScale_);
    const auto badgeFont = skin_->getBaseFontBold().withHeight(font.getHeight());
    const auto label = juce::String(warning_
                                        ? PluginDisplayNames::FooterPanel::kSeverityWarningPrefix
                                        : PluginDisplayNames::FooterPanel::kSeverityInfoPrefix);
    const auto chrome = badgeChrome();
    const auto& metrics = chrome.metrics;
    const auto badge = chrome.badge;
    const auto close = chrome.close;
    const auto separator = TSS::stickySeveritySeparatorBounds(badge, metrics);

    g.setColour(severityColour);
    g.fillRect(badge);
    g.setColour(badgeText);
    g.fillRect(separator);
    TSS::paintSeverityCloseGlyphInSquare(
        g,
        { close,
          TSS::makeSeverityCloseCrossShape(),
          closeHovered_
              ? skin_->getColour(SkinObjectType::kFooterMessage,
                                 SkinColourProperty::kGlyph,
                                 SkinColourState::kHover)
              : badgeText });

    auto labelArea = badge;
    labelArea.removeFromLeft(TSS::stickySeverityCloseStripWidth(metrics));
    g.setFont(badgeFont);
    g.setColour(badgeText);
    g.drawText(label, labelArea, juce::Justification::centred, false);

    auto messageArea = getLocalBounds().withTrimmedLeft(labelColumnWidth_);
    g.setFont(font);
    g.setColour(severityColour);
    const auto fitted = TSS::TextFitHelpers::fitWithAsciiEllipsis(
        message_,
        font,
        static_cast<float>(messageArea.getWidth()),
        false);
    g.drawText(fitted, messageArea, juce::Justification::centredLeft, false);
}

void MasterLoadFailureRow::mouseUp(const juce::MouseEvent& event)
{
    if (event.mouseWasClicked() && closeBounds().contains(event.getPosition()) && onDismiss_)
        onDismiss_();
}

void MasterLoadFailureRow::mouseMove(const juce::MouseEvent& event)
{
    const bool hovered = closeBounds().contains(event.getPosition());
    if (hovered == closeHovered_)
        return;

    closeHovered_ = hovered;
    repaint();
}

void MasterLoadFailureRow::mouseExit(const juce::MouseEvent&)
{
    if (! closeHovered_)
        return;

    closeHovered_ = false;
    repaint();
}
