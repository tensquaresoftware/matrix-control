#include "GUI/Helpers/LockDimmingFilm.h"

#include "GUI/Dialogs/DialogMatrixHelpers.h"
#include "GUI/Helpers/LockDimmingFilmPolicy.h"
#include "GUI/Skins/ColourChart.h"
#include "GUI/Skins/ISkin.h"

namespace
{
    constexpr float kTitleFontHeightDesign = 48.0f;
    constexpr float kHintToTitleRatio = 0.45f;
    constexpr float kTitleHintGapRatio = 0.35f;
    constexpr float kHorizontalPaddingDesign = 36.0f;
    constexpr float kPlatePadXDesign = 28.0f;
    constexpr float kPlatePadYDesign = 18.0f;
    constexpr float kPlatePadBottomExtraDesign = 5.0f;
    // Settled ink = flash darkened toward black (stays red — never pink/white).
    constexpr float kSettledDarkenTowardBlack = 0.45f;
    constexpr int kEntranceFrameHz = 60;
    // kRed600 sits just above this. Near-black and neutral gray footer ink does not.
    constexpr float kMinAlertPerceivedBrightness = 0.35f;
    constexpr float kMinAlertSaturation = 0.45f;

    static_assert(kHintToTitleRatio >= 0.40f && kHintToTitleRatio <= 0.50f,
                  "Hint height stays between 40% and 50% of the title");

    struct BannerDraw
    {
        juce::Font titleFont { juce::FontOptions{} };
        juce::Font hintFont { juce::FontOptions{} };
        juce::Rectangle<float> titleBounds;
        juce::Rectangle<float> hintBounds;
        juce::Rectangle<float> plateBounds;
    };

    struct BannerLayoutInput
    {
        juce::Font titleFont { juce::FontOptions{} };
        juce::Font hintFont { juce::FontOptions{} };
        juce::Rectangle<float> filmBounds;
        float availableWidth = 0.0f;
        float uiScale = 1.0f;
        juce::String title;
        juce::String hint;
    };

    BannerDraw layoutBannerDraw(const BannerLayoutInput& input)
    {
        BannerDraw draw;
        draw.titleFont = input.titleFont;
        draw.hintFont = input.hintFont;

        float titleWidth = juce::GlyphArrangement::getStringWidth(draw.titleFont, input.title);
        float hintWidth = juce::GlyphArrangement::getStringWidth(draw.hintFont, input.hint);
        const float widest = juce::jmax(titleWidth, hintWidth);
        if (widest > input.availableWidth && widest > 0.0f)
        {
            const float scale = input.availableWidth / widest;
            draw.titleFont = draw.titleFont.withHeight(draw.titleFont.getHeight() * scale);
            draw.hintFont = draw.hintFont.withHeight(draw.hintFont.getHeight() * scale);
            titleWidth *= scale;
            hintWidth *= scale;
        }

        const float titleHeight = draw.titleFont.getHeight();
        const float hintHeight = draw.hintFont.getHeight();
        const float gap = titleHeight * kTitleHintGapRatio;
        const float stackHeight = titleHeight + gap + hintHeight;
        const float top = input.filmBounds.getCentreY() - (stackHeight * 0.5f);
        const float x = input.filmBounds.getX();
        const float width = input.filmBounds.getWidth();

        draw.titleBounds = { x, top, width, titleHeight };
        draw.hintBounds = { x, top + titleHeight + gap, width, hintHeight };

        const float padX = kPlatePadXDesign * input.uiScale;
        // Same design pad top and bottom; add hint descent + 5 px so the lower gap matches optically.
        const float padTop = kPlatePadYDesign * input.uiScale;
        const float padBottom = padTop + draw.hintFont.getDescent()
            + (kPlatePadBottomExtraDesign * input.uiScale);
        const float contentWidth = juce::jmax(titleWidth, hintWidth);
        const float plateWidth = contentWidth + (2.0f * padX);
        const float plateHeight = stackHeight + padTop + padBottom;
        draw.plateBounds = { input.filmBounds.getCentreX() - (plateWidth * 0.5f),
                             top - padTop,
                             plateWidth,
                             plateHeight };
        return draw;
    }

    bool footerErrorStaysReadableOnFilm(juce::Colour error)
    {
        return error.getPerceivedBrightness() >= kMinAlertPerceivedBrightness
            && error.getSaturation() >= kMinAlertSaturation;
    }

    juce::Colour alertBannerColour(const TSS::ISkin& skin, float vividAmount)
    {
        auto flash = skin.getColour(TSS::SkinObjectType::kFooterMessage,
                                    TSS::SkinColourProperty::kText,
                                    TSS::SkinColourState::kError);
        if (! footerErrorStaysReadableOnFilm(flash))
            flash = juce::Colour(ColourChart::kRed500);

        const auto settled = flash.interpolatedWith(juce::Colours::black, kSettledDarkenTowardBlack);
        return settled.interpolatedWith(flash, juce::jlimit(0.0f, 1.0f, vividAmount));
    }
}

namespace TSS
{
    LockDimmingFilm::LockDimmingFilm()
    {
        setInterceptsMouseClicks(true, false);
        setOpaque(false);
    }

    void LockDimmingFilm::setHoles(std::vector<juce::Rectangle<int>> holes)
    {
        holes_ = std::move(holes);
        repaint();
    }

    void LockDimmingFilm::setSkin(const ISkin& skin)
    {
        // Colour and brand font only - do not restart the entrance / loop clock.
        const bool skinChanged = skin_ != &skin;
        skin_ = &skin;

        if (skinChanged || ! fontsReady_)
            refreshCachedFonts();

        repaint();
    }

    void LockDimmingFilm::setUiScale(float uiScale)
    {
        if (juce::approximatelyEqual(uiScale_, uiScale) && fontsReady_)
            return;

        uiScale_ = uiScale;
        refreshCachedFonts();
        repaint();
    }

    void LockDimmingFilm::setBannerKind(LockDimmingBannerKind kind)
    {
        const bool bannerWasShowing = isVisible();
        const bool arm = lockDimmingBannerShouldArmEntrance(bannerKind_, kind, bannerWasShowing);
        bannerKind_ = kind;

        if (arm)
        {
            // Stamp the clock only once the film is on screen, so shell
            // construction cannot burn the entrance before the peer shows.
            entrancePending_ = true;
            stopEntrance();
            beginEntranceIfShowing();
        }
        else if (kind == LockDimmingBannerKind::kOff)
        {
            entrancePending_ = false;
            stopEntrance();
        }

        repaint();
    }

    void LockDimmingFilm::setVisible(bool shouldBeVisible)
    {
        const bool hiding = isVisible() && ! shouldBeVisible;
        juce::Component::setVisible(shouldBeVisible);

        if (hiding)
        {
            entrancePending_ = false;
            stopEntrance();
        }
    }

    void LockDimmingFilm::visibilityChanged()
    {
        if (isShowing())
            beginEntranceIfShowing();
    }

    void LockDimmingFilm::paint(juce::Graphics& g)
    {
        beginEntranceIfShowing();

        for (const auto& hole : holes_)
            g.excludeClipRegion(hole);

        g.setColour(juce::Colours::black.withAlpha(kFilmIntensity));
        g.fillRect(getLocalBounds());
        paintBanner(g);
    }

    bool LockDimmingFilm::hitTest(int x, int y)
    {
        return lockDimmingFilmBlocksPoint(holes_, x, y);
    }

    void LockDimmingFilm::timerCallback()
    {
        if (! lockDimmingBannerTimerShouldRun(bannerKind_))
        {
            entranceActive_ = false;
            stopTimer();
        }

        repaint();
    }

    void LockDimmingFilm::refreshCachedFonts()
    {
        if (skin_ == nullptr)
        {
            fontsReady_ = false;
            return;
        }

        const float titleHeight = kTitleFontHeightDesign * uiScale_;
        titleFont_ = skin_->getBrandFontBold().withHeight(titleHeight);
        hintFont_ = titleFont_.withHeight(titleHeight * kHintToTitleRatio);
        fontsReady_ = titleHeight > 0.0f;
    }

    void LockDimmingFilm::paintBanner(juce::Graphics& g) const
    {
        if (skin_ == nullptr || ! fontsReady_ || bannerKind_ == LockDimmingBannerKind::kOff)
            return;

        const auto copy = lockDimmingBannerCopy(bannerKind_);
        if (copy.title == nullptr || copy.hint == nullptr)
            return;

        const float available = static_cast<float>(getWidth()) - (2.0f * kHorizontalPaddingDesign * uiScale_);
        if (available <= 1.0f)
            return;

        BannerLayoutInput input;
        input.titleFont = titleFont_;
        input.hintFont = hintFont_;
        input.filmBounds = getLocalBounds().toFloat();
        input.availableWidth = available;
        input.uiScale = uiScale_;
        input.title = copy.title;
        input.hint = copy.hint;

        const auto draw = layoutBannerDraw(input);
        const auto visual = lockDimmingBannerEntranceVisual(entranceElapsedMs());
        const float border = static_cast<float>(DialogMatrixHelpers::kBorderThickness) * uiScale_;

        // Same grey chrome language as Settings / modal dialogs (outer border, inner plate).
        g.setColour(skin_->getColour(SkinObjectType::kDialog, SkinColourProperty::kBorder)
                        .withAlpha(visual.opacity));
        g.fillRect(draw.plateBounds);
        g.setColour(juce::Colour(ColourChart::kBlack));
        g.fillRect(draw.plateBounds.reduced(border));

        g.setColour(alertBannerColour(*skin_, visual.vividAmount).withAlpha(visual.opacity));
        g.setFont(draw.titleFont);
        g.drawText(input.title, draw.titleBounds, juce::Justification::centred, false);
        g.setFont(draw.hintFont);
        g.drawText(input.hint, draw.hintBounds, juce::Justification::centred, false);
    }

    void LockDimmingFilm::beginEntranceIfShowing()
    {
        if (! entrancePending_ || ! isShowing())
            return;

        entrancePending_ = false;
        startEntrance();
    }

    void LockDimmingFilm::startEntrance()
    {
        entranceStartMs_ = juce::Time::getMillisecondCounterHiRes();
        entranceActive_ = true;
        startTimerHz(kEntranceFrameHz);
    }

    void LockDimmingFilm::stopEntrance()
    {
        entranceActive_ = false;
        stopTimer();
    }

    double LockDimmingFilm::entranceElapsedMs() const
    {
        if (! entranceActive_)
            return kLockDimmingBannerEntranceMs;

        return juce::Time::getMillisecondCounterHiRes() - entranceStartMs_;
    }
}
