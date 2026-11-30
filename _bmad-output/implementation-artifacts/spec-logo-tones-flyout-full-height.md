---
title: 'Restore full-height TONES logo family flyout'
type: 'bugfix'
created: '2026-11-30'
status: 'done'
route: 'oneshot'
review_loop_iteration: 0
baseline_commit: '960bafd6caae1e8d33a8fe1bbf0404a10556181b'
context:
  - '{project-root}/Source/GUI/Widgets/HeaderLogoPopupMenu.cpp'
  - '{project-root}/Source/GUI/Widgets/HeaderLogoPopupMenuFlyout.cpp'
  - '{project-root}/_bmad-output/implementation-artifacts/spec-logo-popup-vst3.md'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** Hovering Skin > TONES no longer shows the full side list of fifteen tones; the flyout is clipped to the main logo menu height, so lower tones are hidden unless the user discovers mouse-wheel scroll.

**Approach:** Let the TONES family flyout use its preferred full height again when the editor allows, while keeping the Ableton-safe main-panel-only Y clamp; keep wheel scroll only as a fallback when the parent must clip.

</frozen-after-approval>

## Implementation Notes

- Root cause: `75209533` hard-capped `expandedH` / flyout height to `mainPopupHeight_` (blunt Ableton guard). Surgical fix from `spec-logo-popup-vst3.md` is main-panel-only Y clamp — that was kept; the height cap was the UX regression.
- Change in `HeaderLogoPopupMenu::layoutFamilyFlyout`: `expandedH = jmax(mainPopupHeight_, flyoutH)`; parent height clip via `maxH` (mirror of width); `fittedFlyoutH = jmin(flyoutH, getHeight())`. Wheel scroll path unchanged.
- Review: clarified comment that Y must not be clamped with expanded height; deferred Ableton manual smoke, upward-grow-on-short-editors, scroll cue, layout unit tests.
- Build: `macos-debug-arm64` `Matrix-Control_Standalone` green; `lint_touched.py` OK.

## Review Triage Log

- Height growth reopens Ableton Y-slide dismiss — false: retained `maxTopForMain` vs `mainPopupHeight_`; documented failure was clamping Y with expanded height.
- No upward grow when free space is only above — defer: would move main Y against Ableton clamp; clipped fallback remains wheel scroll.
- Tall flyout pinned to host top (`maxY = 0`) ignores `familyRowY` — false: same geometry when host height equals `flyoutH` (pre-cap and post-restore); aligns flyout top with main menu top.
- No scroll cue when still clipped — defer: Intent keeps wheel-only fallback; cue/scrollbar is separate polish.
- Spec incomplete mid-oneshot — false for ship: filled Implementation Notes / triage; oneshot route has no AC section.
- Dropped Ableton warning in comment — low / patched: comment now states not to clamp Y with expanded height.
- Auto-open TONES on `show()` expands host without revisiting grace/hitTest — false: grace, full-host hitTest, and `inputAttemptWhenModal` host-contains checks from `75209533` unchanged and cover the grown host.
- No layout unit tests — defer: already deferred in logo-popup-vst3; not introduced as a new ship gate.
