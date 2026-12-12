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

    // Entrance: one intro flash, then the breath cycle's first rise is the second flash.
    inline constexpr double kLockDimmingBannerEntranceFadeInMs = 180.0;
    inline constexpr double kLockDimmingBannerEntranceSettleMs = 340.0;
    inline constexpr double kLockDimmingBannerEntranceMs =
        kLockDimmingBannerEntranceFadeInMs + kLockDimmingBannerEntranceSettleMs;
    // After intro settle: snappy vivid inhale/leave, then a long visible expire to dark min.
    inline constexpr double kLockDimmingBannerLoopPeriodMs = 5000.0;
    // Match intro flash fade-in duration so the cyclic peak rise feels the same.
    inline constexpr float kLockDimmingBannerBreathRiseFraction = static_cast<float>(
        kLockDimmingBannerEntranceFadeInMs / kLockDimmingBannerLoopPeriodMs);
    inline constexpr float kLockDimmingBannerBreathLeaveVividFraction = 0.08f;
    // Level after leaving vivid; long expire walks from here down to 0.
    inline constexpr float kLockDimmingBannerBreathExpireStart = 0.22f;

    static_assert(kLockDimmingBannerEntranceFadeInMs > 0.0
                      && kLockDimmingBannerEntranceSettleMs > 0.0,
                  "Entrance intro flash phases must be positive");
    static_assert(kLockDimmingBannerLoopPeriodMs > 0.0,
                  "Breath loop period must be positive");
    static_assert(kLockDimmingBannerBreathRiseFraction > 0.0f
                      && kLockDimmingBannerBreathLeaveVividFraction > 0.0f
                      && (kLockDimmingBannerBreathRiseFraction
                          + kLockDimmingBannerBreathLeaveVividFraction) < 0.35f,
                  "Vivid inhale/leave must stay short so expire dominates the period");
    static_assert(kLockDimmingBannerBreathExpireStart > 0.0f
                      && kLockDimmingBannerBreathExpireStart < 0.45f,
                  "Expire start must sit in the darker half of the vivid range");

    struct LockDimmingBannerCopy
    {
        const char* title = nullptr;
        const char* hint = nullptr;
    };

    struct LockDimmingBannerEntranceVisual
    {
        float opacity = 1.0f;
        float vividAmount = 0.0f; // 0 = settled darker red, 1 = vivid flash red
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

    /** True when this refresh should restart the entrance + loop clock. */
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

    inline bool lockDimmingBannerTimerShouldRun(LockDimmingBannerKind kind) noexcept
    {
        return kind != LockDimmingBannerKind::kOff;
    }

    inline float lockDimmingBannerSmoothstep01(float t) noexcept
    {
        const float x = juce::jlimit(0.0f, 1.0f, t);
        return x * x * (3.0f - 2.0f * x);
    }

    /**
     * Snappy rise to vivid, snappy leave toward expire-start, then a long linear expire
     * down to 0 (visible "exhale"). Period ends at 0 so the next rise joins cleanly.
     */
    inline float lockDimmingBannerBreathVivid(float turn01) noexcept
    {
        const float t = juce::jlimit(0.0f, 1.0f, turn01);
        const float riseEnd = kLockDimmingBannerBreathRiseFraction;
        const float leaveEnd = riseEnd + kLockDimmingBannerBreathLeaveVividFraction;
        const float expireStart = kLockDimmingBannerBreathExpireStart;

        if (t < riseEnd)
        {
            // Same smoothstep rise as the intro flash fade-in.
            return lockDimmingBannerSmoothstep01(t / riseEnd);
        }

        if (t < leaveEnd)
        {
            const float u = (t - riseEnd) / (leaveEnd - riseEnd);
            const float eased = lockDimmingBannerSmoothstep01(u);
            return 1.0f + (expireStart - 1.0f) * eased; // leave vivid quickly
        }

        const float u = (t - leaveEnd) / (1.0f - leaveEnd);
        return expireStart * (1.0f - u); // long progressive expire to dark min
    }

    /**
     * Intro flash (fade-in + settle to dark), then the 5 s breath whose first rise is the
     * second flash — avoids a third pulse at the handoff (red-to-red).
     */
    inline LockDimmingBannerEntranceVisual lockDimmingBannerEntranceVisual(double elapsedMs) noexcept
    {
        LockDimmingBannerEntranceVisual visual;

        if (elapsedMs < 0.0)
            return visual;

        const double fadeInEnd = kLockDimmingBannerEntranceFadeInMs;
        const double settleEnd = fadeInEnd + kLockDimmingBannerEntranceSettleMs;

        if (elapsedMs < fadeInEnd)
        {
            const float t = lockDimmingBannerSmoothstep01(
                static_cast<float>(elapsedMs / kLockDimmingBannerEntranceFadeInMs));
            visual.opacity = t;
            visual.vividAmount = t;
            return visual;
        }

        visual.opacity = 1.0f;

        if (elapsedMs < settleEnd)
        {
            const double local = elapsedMs - fadeInEnd;
            const float t = lockDimmingBannerSmoothstep01(
                static_cast<float>(local / kLockDimmingBannerEntranceSettleMs));
            visual.vividAmount = 1.0f - t;
            return visual;
        }

        const double afterEntrance = elapsedMs - kLockDimmingBannerEntranceMs;
        const double phase = std::fmod(afterEntrance, kLockDimmingBannerLoopPeriodMs);
        const float turn = static_cast<float>(phase / kLockDimmingBannerLoopPeriodMs);
        visual.vividAmount = lockDimmingBannerBreathVivid(turn);
        return visual;
    }
}
