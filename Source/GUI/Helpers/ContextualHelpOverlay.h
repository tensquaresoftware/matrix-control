#pragma once

#include <limits>

#include <juce_core/juce_core.h>

#include "Shared/Definitions/PluginIDs.h"

namespace TSS
{
    /** Display-only left-band help state — never written to APVTS sticky properties. */
    class ContextualHelpOverlay
    {
    public:
        void setDetail(const juce::String& detailText)
        {
            detail_ = detailText;
        }

        void clear()
        {
            detail_.clear();
        }

        bool isActive() const
        {
            return detail_.isNotEmpty();
        }

        const juce::String& getDetail() const
        {
            return detail_;
        }

    private:
        juce::String detail_;
    };

    /** Clamp invalid / missing preference ids to SHOW (session compatibility). */
    inline int normalizeContextualHelpPreference(int preferenceRaw)
    {
        using namespace PluginIDs::Settings::ContextualHelp;

        if (preferenceRaw == kShow || preferenceRaw == kHide)
            return preferenceRaw;

        return kDefault;
    }

    /** True when furtive HELP overlays may be shown (SHOW, or invalid → SHOW). */
    inline bool isContextualHelpPreferenceEnabled(int preferenceRaw)
    {
        return normalizeContextualHelpPreference(preferenceRaw)
               == PluginIDs::Settings::ContextualHelp::kShow;
    }

    /** True when preference change must clear the HELP overlay (HIDE after normalize). */
    inline bool shouldClearContextualHelpOverlayForPreference(int preferenceRaw)
    {
        return normalizeContextualHelpPreference(preferenceRaw)
               == PluginIDs::Settings::ContextualHelp::kHide;
    }

    /** True when the left band should paint help instead of the sticky APVTS message.
        Info and warning yield to HELP after a later mouse move. An error stays visible. */
    inline bool shouldPaintContextualHelpOverSticky(bool overlayActive,
                                                    bool errorStickyPresent = false)
    {
        return overlayActive && ! errorStickyPresent;
    }

    /** HELP may appear when enabled, no error is showing, and the pointer has
        moved again after the last action message. */
    inline bool shouldShowContextualHelp(bool preferenceEnabled,
                                         bool errorStickyPresent,
                                         bool suppressedUntilMouseMove)
    {
        return preferenceEnabled && ! errorStickyPresent && ! suppressedUntilMouseMove;
    }

    struct ContextualHelpPointerSample
    {
        int x = 0;
        int y = 0;
    };

    /** Ignore hover re-entry and 1 px jitter after an action message.
        HELP may return only after a real pointer move. */
    inline bool contextualHelpPointerMovedEnough(ContextualHelpPointerSample anchor,
                                                 ContextualHelpPointerSample now)
    {
        constexpr int kThresholdPx = 4;
        const int dx = now.x - anchor.x;
        const int dy = now.y - anchor.y;
        return (dx * dx + dy * dy) >= (kThresholdPx * kThresholdPx);
    }

    /** Production handshake: sticky arms HELP hide; mouseEnter is not a move. */
    struct ContextualHelpSuppressGate
    {
        bool suppressedUntilMouseMove = false;
        ContextualHelpPointerSample anchor {};

        void onStickyChanged(bool hasSticky, ContextualHelpPointerSample now)
        {
            if (hasSticky)
            {
                suppressedUntilMouseMove = true;
                anchor = now;
                return;
            }

            suppressedUntilMouseMove = false;
        }

        void notePointerMoved(ContextualHelpPointerSample now)
        {
            if (suppressedUntilMouseMove
                && contextualHelpPointerMovedEnough(anchor, now))
                suppressedUntilMouseMove = false;
        }

        void noteMouseEnter() noexcept
        {
            // Re-entry after a dialog closes is not a pointer move.
        }
    };

    /**
     * Anti-flicker leave gate: apply clear only if this delayed callback is still current
     * and no bound control is still under the pointer.
     * Keyboard focus alone must not block clear after mouseExit — focus shows HELP via the
     * focus listener; leaving to empty GUI must drop HELP so sticky footer paint returns.
     */
    inline bool shouldClearContextualHelpOverlay(int scheduledGeneration,
                                                 int currentGeneration,
                                                 bool anyBoundControlHovered)
    {
        if (scheduledGeneration != currentGeneration)
            return false;

        return ! anyBoundControlHovered;
    }

    /**
     * Keep the HELP overlay while a combo / logo popup is still in play
     * (focus inside the menu, or the menu still modal). Caller should reschedule clear.
     */
    inline bool shouldDeferContextualHelpClearForMutatorPopup(bool focusInsidePopup,
                                                              bool popupModalActive)
    {
        return focusInsidePopup || popupModalActive;
    }

    /** True when clear may drop the overlay because this caller still owns the epoch. */
    inline bool shouldClearContextualHelpOverlayForEpoch(int ownedEpoch, int currentEpoch)
    {
        return ownedEpoch > 0 && ownedEpoch == currentEpoch;
    }

    /** Monotonic overlay epoch with wrap at INT_MAX (same policy as FooterPanel). */
    inline int nextContextualHelpOverlayEpoch(int currentEpoch)
    {
        if (currentEpoch == std::numeric_limits<int>::max())
            return 1;

        return currentEpoch + 1;
    }

    /**
     * Epoch-scoped clear shared by FooterPanel and unit tests.
     * Returns true when the overlay was cleared.
     */
    inline bool clearContextualHelpOverlayDetailIfEpoch(ContextualHelpOverlay& overlay,
                                                        int ownedEpoch,
                                                        int currentEpoch)
    {
        if (! shouldClearContextualHelpOverlayForEpoch(ownedEpoch, currentEpoch))
            return false;

        if (! overlay.isActive())
            return false;

        overlay.clear();
        return true;
    }
}
