#pragma once

#include <cmath>
#include <vector>

#include <juce_gui_basics/juce_gui_basics.h>

#include "Core/MIDI/EditorOutboundGate.h"
#include "Shared/Definitions/MatrixDeviceTypes.h"
#include "Shared/Definitions/PluginDisplayNames.h"

namespace TSS
{
    /** Hole set for the MainComponent lock dimming film (spec I/O matrix). */
    enum class LockDimmingFilmMode
    {
        kOff,                 // Device OK, Compare off — film hidden
        kHeaderFooterOnly,    // Device lock (and equivalents) — no COMPARE hole
        kHeaderFooterCompare  // Compare + supported device — Header + Footer + COMPARE
    };

    /**
     * Resolves film visibility and hole policy from APVTS-derived lock inputs.
     * Device lock wins over Compare (no COMPARE hole when both are true).
     */
    inline LockDimmingFilmMode resolveLockDimmingFilmMode(bool deviceDetected,
                                                          MatrixDeviceTypes::Type deviceType,
                                                          bool compareActive,
                                                          bool deviceMidiUnresponsive = false) noexcept
    {
        const bool deviceLocked = Core::isSectionLocked(
            deviceDetected, deviceType, false, deviceMidiUnresponsive);

        if (deviceLocked)
            return LockDimmingFilmMode::kHeaderFooterOnly;

        if (compareActive)
            return LockDimmingFilmMode::kHeaderFooterCompare;

        return LockDimmingFilmMode::kOff;
    }

    inline bool lockDimmingFilmIncludesCompareHole(LockDimmingFilmMode mode) noexcept
    {
        return mode == LockDimmingFilmMode::kHeaderFooterCompare;
    }

    inline bool lockDimmingFilmIsActive(LockDimmingFilmMode mode) noexcept
    {
        return mode != LockDimmingFilmMode::kOff;
    }

    /** True when the film should capture the point (outside all holes). */
    inline bool lockDimmingFilmBlocksPoint(const std::vector<juce::Rectangle<int>>& holes,
                                           int x,
                                           int y) noexcept
    {
        for (const auto& hole : holes)
        {
            if (hole.contains(x, y))
                return false;
        }

        return true;
    }

    /** Centered body banner while the dimming film is up. Off for Compare-only and unsupported devices. */
    enum class LockDimmingBannerKind : int
    {
        kOff = 0,
        kNotConnected,
        kNotResponding
    };

    inline constexpr double kLockDimmingBannerEntranceMs = 700.0;
    inline constexpr float kLockDimmingBannerFadePortion = 0.45f;

    static_assert(kLockDimmingBannerFadePortion > 0.0f && kLockDimmingBannerFadePortion < 1.0f,
                  "Banner fade must finish before the entrance ends");

    struct LockDimmingBannerCopy
    {
        const char* title = nullptr;
        const char* hint = nullptr;
    };

    struct LockDimmingBannerEntranceVisual
    {
        float opacity = 1.0f;
        float lightPulse = 0.0f;
    };

    /**
     * Disconnect and MIDI-unresponsive device locks get a banner.
     * Compare-only dimming and a detected unsupported device stay off.
     * Compare does not hide a real device lock.
     */
    inline LockDimmingBannerKind resolveLockDimmingBannerKind(bool deviceDetected,
                                                              MatrixDeviceTypes::Type deviceType,
                                                              bool compareActive,
                                                              bool deviceMidiUnresponsive) noexcept
    {
        const bool supported = MatrixDeviceTypes::isSupportedMatrixDevice(deviceType);
        const bool compareOnly = compareActive
            && deviceDetected
            && supported
            && ! deviceMidiUnresponsive;

        if (compareOnly || (deviceDetected && ! supported))
            return LockDimmingBannerKind::kOff;

        if (! deviceDetected)
            return LockDimmingBannerKind::kNotConnected;

        if (deviceMidiUnresponsive)
            return LockDimmingBannerKind::kNotResponding;

        return LockDimmingBannerKind::kOff;
    }

    inline LockDimmingBannerCopy lockDimmingBannerCopy(LockDimmingBannerKind kind) noexcept
    {
        switch (kind)
        {
            case LockDimmingBannerKind::kNotConnected:
                return { PluginDisplayNames::DeviceLockBanner::kNotConnectedTitle,
                         PluginDisplayNames::DeviceLockBanner::kNotConnectedHint };
            case LockDimmingBannerKind::kNotResponding:
                return { PluginDisplayNames::DeviceLockBanner::kNotRespondingTitle,
                         PluginDisplayNames::DeviceLockBanner::kNotRespondingHint };
            case LockDimmingBannerKind::kOff:
                break;
        }

        return {};
    }

    /** True when this refresh should start the one-shot fade / light pulse. */
    inline bool lockDimmingBannerShouldArmEntrance(LockDimmingBannerKind previousKind,
                                                   LockDimmingBannerKind nextKind,
                                                   bool bannerWasShowing) noexcept
    {
        if (nextKind == LockDimmingBannerKind::kOff)
            return false;

        if (! bannerWasShowing || previousKind == LockDimmingBannerKind::kOff)
            return true;

        return previousKind != nextKind;
    }

    inline bool lockDimmingBannerTimerShouldRun(LockDimmingBannerKind kind, double elapsedMs) noexcept
    {
        return kind != LockDimmingBannerKind::kOff && elapsedMs < kLockDimmingBannerEntranceMs;
    }

    /** One fade-in and one brightness hump, then a settled full-opacity sample (no loop). */
    inline LockDimmingBannerEntranceVisual lockDimmingBannerEntranceVisual(double elapsedMs) noexcept
    {
        LockDimmingBannerEntranceVisual settled;

        if (elapsedMs < 0.0 || elapsedMs >= kLockDimmingBannerEntranceMs)
            return settled;

        const float t = static_cast<float>(elapsedMs / kLockDimmingBannerEntranceMs);
        const float fadeT = juce::jmin(1.0f, t / kLockDimmingBannerFadePortion);
        const float fade = fadeT * fadeT * (3.0f - 2.0f * fadeT);

        settled.opacity = fade;
        settled.lightPulse = std::sin(juce::MathConstants<float>::pi * t);
        return settled;
    }
}
