#pragma once

#include <vector>

#include <juce_gui_basics/juce_gui_basics.h>

class LockDimmingFilmPolicyTests;

namespace TSS
{
    enum class LockDimmingBannerKind : int;

    class ISkin;

    /**
     * Full-bounds dimming overlay with geometric holes (no paint + click-through).
     * Device-lock states also paint a centered status banner (visual only).
     * Intensity is a single named constant — calibrate visually via that constant only.
     */
    class LockDimmingFilm : public juce::Component,
                            private juce::Timer
    {
    public:
        static constexpr float kFilmIntensity = 0.75f;

        LockDimmingFilm();
        ~LockDimmingFilm() override = default;

        void setHoles(std::vector<juce::Rectangle<int>> holes);
        void setSkin(const ISkin& skin);
        void setUiScale(float uiScale);
        void setBannerKind(LockDimmingBannerKind kind);

        void paint(juce::Graphics& g) override;
        void setVisible(bool shouldBeVisible) override;
        void visibilityChanged() override;
        bool hitTest(int x, int y) override;

    private:
        friend class ::LockDimmingFilmPolicyTests;

        void refreshCachedFonts();
        void paintBanner(juce::Graphics& g) const;
        void beginEntranceIfShowing();
        void startEntrance();
        void stopEntrance();
        double entranceElapsedMs() const;
        bool isEntranceTimerRunning() const noexcept { return isTimerRunning(); }
        void timerCallback() override;

        std::vector<juce::Rectangle<int>> holes_;
        const ISkin* skin_ = nullptr;
        float uiScale_ = 1.0f;
        LockDimmingBannerKind bannerKind_ {};
        juce::Font titleFont_ { juce::FontOptions{} };
        juce::Font hintFont_ { juce::FontOptions{} };
        bool fontsReady_ = false;
        bool entrancePending_ = false;
        bool entranceActive_ = false;
        double entranceStartMs_ = 0.0;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LockDimmingFilm)
    };
}
