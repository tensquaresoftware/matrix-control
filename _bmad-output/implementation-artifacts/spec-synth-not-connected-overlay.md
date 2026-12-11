---
title: 'Synth not connected body overlay'
type: 'feature'
created: '2026-12-11'
status: 'done'
route: 'dispatch'
review_loop_iteration: 0
baseline_commit: 'edefae4104ad5d3ad6337aa3bd9b47de3ff71e2d'
context:
  - '{project-root}/_bmad/custom/ascii-display-strings.md'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** When the editor body is dimmed because no synth is connected (or the synth stops answering MIDI), some skins (especially Black in bright light) make the gray film hard to notice, so testers miss that editing is locked despite the red footer DEVICE badge.

**Approach:** Show a large centered Orbitron brand status title in alert red over the dimmed body, with a smaller all-caps hint under it. Distinguish two device-lock cases with different copy: not connected vs not responding. On each transition into a banner-visible state (including switching between those two titles), run a one-shot fade-in / light pulse, then keep both lines static (no looping blink). Keep existing footer badges and guidance.

**Decisions:**
- Banner visibility: show for true disconnect (`deviceDetected == false`) and for MIDI-unresponsive while still detected; never for Compare-only dimming; never for unsupported (`UNKNOWN`).
- Titles: `SYNTH NOT CONNECTED` vs `SYNTH NOT RESPONDING`.
- Connected hint: `CHECK YOUR MIDI PORTS IN SETTINGS > MIDI & DEVICE` (all caps, no trailing period).
- Unresponsive hint: `WAIT A FEW SECONDS - IF NEEDED, POWER-CYCLE THE SYNTH` (wait-first; soft escalate; power-cycle / PANIC detail stays in footer).

## Boundaries & Constraints

**Always:**
- ASCII-only display strings in `PluginDisplayNames` (no em dash / fancy punctuation).
- Two title/hint pairs driven by policy (disconnect vs unresponsive); all caps; no trailing period on hints.
  - Not connected: title `SYNTH NOT CONNECTED`, hint `CHECK YOUR MIDI PORTS IN SETTINGS > MIDI & DEVICE`.
  - Not responding: title `SYNTH NOT RESPONDING`, hint `WAIT A FEW SECONDS - IF NEEDED, POWER-CYCLE THE SYNTH`.
- Orbitron via existing `Skin::getBrandFontBold()` (same brand face as the logo).
- Alert red from the skin FooterMessage error path (same family as DEVICE not-connected chrome).
- Overlay lives in the dimmed body zone (header and footer stay clear / usable).
- One-shot entrance motion only; then static text. Re-arm when banner kind changes (connected ↔ unresponsive) or when banner becomes visible again after hide.
- Mouse blocking stays on the existing dimming film; the banner is paint/visual only (no new modal).

**Never:**
- Continuous blink / looping flash on either line.
- Showing this banner during Compare-only dimming.
- Showing either title when the connected device is unsupported (`UNKNOWN` footer detail).
- Using `SYNTH NOT CONNECTED` copy for the unresponsive case (or the reverse).
- Replacing or removing footer DEVICE badges / lock guidance strings.
- Global AffineTransform scaling of the main UI.

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Disconnect enter | `deviceDetected == false`, device-lock film on | Title `SYNTH NOT CONNECTED` + connected hint; one-shot fade/pulse then static | N/A |
| Unresponsive enter | Detected + `deviceMidiUnresponsive`, device-lock film on | Title `SYNTH NOT RESPONDING` + unresponsive hint; one-shot fade/pulse then static | N/A |
| Kind switch | Disconnect ↔ unresponsive while film stays up | Copy swaps; entrance pulse re-arms once | N/A |
| Still same lock | Same banner kind remains | Banner stays static; no re-trigger pulse | N/A |
| Recover | Film off or Compare-only | Banner hidden; timer stopped | N/A |
| Re-enter | Leaves then re-enters banner-visible state | Pulse runs again once | N/A |
| Compare only | Supported device, Compare on | Film may be on; banner off | N/A |
| Unsupported device | Detected but not Matrix-1000/6/6R | Film on; banner off (footer UNKNOWN) | N/A |
| Skin change while shown | Look / skin switches while banner visible | Colours/fonts refresh from current skin; no extra pulse | N/A |

</frozen-after-approval>

## Code Map

- `Source/GUI/Helpers/LockDimmingFilm.h` / `.cpp` -- Existing black alpha film with holes; extend paint (and timer) for centered banner + entrance animation, or add a tightly coupled child owned here.
- `Source/GUI/Helpers/LockDimmingFilmPolicy.h` -- Film mode resolution; add pure helpers for banner kind (`off` / `notConnected` / `notResponding`) from deviceDetected / deviceType / unresponsive / compare.
- `Source/GUI/MainComponent.cpp` -- `refreshLockDimmingFilm` already flips film visibility; pass banner kind (and skin) into the film when refreshing so entrance pulse can arm on rising edge or kind change.
- `Source/Shared/Definitions/PluginDisplayNames.h` -- Constants for both title/hint pairs; ASCII only.
- `Source/GUI/Skins/Skin.cpp` / `ISkinFonts.h` -- Reuse `getBrandFontBold()`; do not invent a second Orbitron loader.
- `Source/GUI/Panels/MainComponent/FooterPanel/FooterPanel.cpp` -- Reference only for error colour key (`kFooterMessage` / error text); do not change footer layout. Existing `kDeviceUnresponsiveGuidance` remains footer copy.
- `Tests/Unit/LockDimmingFilmPolicyTests.cpp` -- Extend (or sibling) for banner kind matrix rows.

## Tasks & Acceptance

**Execution:**
- [x] `Source/Shared/Definitions/PluginDisplayNames.h` -- Add all-caps title + hint constants for not-connected and not-responding (ASCII, no trailing periods on hints).
- [x] `Source/GUI/Helpers/LockDimmingFilmPolicy.h` (+ tests) -- Add banner-kind helper: off / notConnected / notResponding; never for Compare-only or unsupported.
- [x] `Source/GUI/Helpers/LockDimmingFilm.h` / `.cpp` -- Paint centered Orbitron title + smaller hint in skin alert red from kind; one-shot fade/pulse on become-visible or kind change; static thereafter; stop timer when hidden.
- [x] `Source/GUI/MainComponent.cpp` -- On `refreshLockDimmingFilm`, drive banner kind from policy + supply skin/colours; preserve hole / z-order / mouse block behaviour.
- [x] `CMakeLists.txt` -- Register any new `.cpp` only if a new translation unit is added (prefer extending existing film files).
- [x] `Tests/Unit/LockDimmingFilmPolicyTests.cpp` -- Cover disconnect / unresponsive / unsupported / Compare / healthy matrix for banner kind.

**Acceptance Criteria:**
- Given no synth detected, when the body dimming film appears, then a large red Orbitron `SYNTH NOT CONNECTED` and the connected hint are centered in the dimmed zone, with a single entrance fade/pulse then static text.
- Given a detected but MIDI-unresponsive synth under device lock, when the film is visible, then the title is `SYNTH NOT RESPONDING` with the chosen unresponsive hint (not the connected ports hint).
- Given Compare-only dimming on a supported responsive device, when the film is visible, then the banner is not shown.
- Given an unsupported Matrix-family device, when the film is visible, then the banner is not shown.
- Given the banner is already visible and the lock kind is unchanged, when time passes, then neither line blinks in a loop.
- Given footer DEVICE chrome, when this feature ships, then existing red badges and lock guidance strings remain unchanged.

## Implementation Notes

Banner kind, copy, and the one-shot entrance curve live in `LockDimmingFilmPolicy.h`. `LockDimmingFilm` paints the title and hint in the film's local centre after the hole clip, using `Skin::getBrandFontBold()` and FooterMessage error text. The entrance timer (700 ms, 60 Hz) starts when the banner becomes visible or the kind changes, then stops; hiding the film stops it too. `MainComponent::refreshLockDimmingFilm` applies the kind before `setVisible(true)` so a rising edge still counts as not-yet-showing. No new translation unit; `LockDimmingFilm.cpp` is also linked into `Matrix-Control_Tests` so the film timer tests can run. Manual standalone checks in the spec were not run in this session.

## Spec Change Log

## Review Triage Log

- false — Blind Hunter: drawText curtail / width under-measure risk — today's all-caps hints fit the 1308 design width with padding; no demonstrated cut-off with shipped copy.
- low (rejected) — Blind Hunter: centre offset ~8 design px vs body band — users will not notice; hole-aware layout adds complexity beyond a direct fix.
- low (rejected) — Blind Hunter: rebuild layout every entrance frame — 700 ms at 60 Hz is cheap; no named everyday harm.
- low (rejected) — Blind Hunter: friend test class writing private timer fields — test-only smell; no product harm.
- medium → patch — Blind Hunter: entrance wall-clock can finish before the editor peer is showing (attach during shell construction) — one-shot fade/pulse never seen on cold-start disconnect; defer arm until `isShowing()` / first paint.
- medium → patch — Blind Hunter: Cream Minimal / Black Minimal FooterMessage error text is near-black or gray, nearly invisible as ink on the 75% black film — keep FooterMessage when bright enough, else fall back to chart alert red so the banner stays readable.
- defer — Blind Hunter: no accessibility name/description on the blocking film — film already blocked body without AT; out of this story's locked intent.
- defer — Blind Hunter: host hide/show without destroying may skip re-arm — uncommon; same-kind visible path already correct for normal disconnect cycles.
- defer (verification-gap) — MainComponent refresh/sync path never constructed in Tests — no editor-shell harness; policy + film unit coverage remains.
- defer (verification-gap) — MainComponent::setSkin forward to film untested via editor path — same harness gap; film setSkin behaviour covered directly.
- medium → patch (verification-gap) — paint into image never samples pixels — blank paintBanner would stay green; sample body ink vs hole.
- medium → patch (verification-gap) — skin/scale no-rearm test reapplies same skin and scale 1.0 — must use a second skin and a real scale change.

## Design Notes

Prefer painting the banner on (or as a non-intercepting child of) `LockDimmingFilm` so it automatically shares the film’s holes: header/footer remain undimmed and clickable, and the message sits in the grayed body the tester failed to notice. Arm the entrance animation on rising edge of banner-visible and when banner kind changes (see `becomingActive` pattern in `MainComponent::refreshLockDimmingFilm`).

Hint height ~40–50% of title; both centred horizontally; vertical stack centred in film local bounds. Use skin FooterMessage error text colour so Cream vs Black alert red stays consistent.

## Verification

**Commands:**
- `cmake --build --preset macos-debug-arm64` -- expected: build succeeds
- `ctest --preset macos-debug-arm64 -R LockDimmingFilm` (or run `Matrix-Control_Tests` filtered) -- expected: policy/banner kind tests pass
- `python3 Scripts/quality/lint_touched.py` -- expected: clean on touched C++ under `Source/` / `Tests/`

**Manual checks:**
- Standalone, Black skin, bright ambient: disconnect MIDI → `SYNTH NOT CONNECTED` obvious over body; header ports + footer still usable; no continuous blink.
- Force / reproduce unresponsive path → `SYNTH NOT RESPONDING` + adapted hint (not the ports hint).
- Reconnect then disconnect again → pulse plays once each entry.
- Compare mode on connected synth → film without this banner.
