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

**Approach:** Show a large centered Orbitron brand status title in alert red over the dimmed body, with a smaller all-caps hint under it. Distinguish two device-lock cases with different copy: not connected vs not responding. On each transition into a banner-visible state (including switching between those two titles), run a one-shot fade-in / light pulse, then keep a soft red-to-red breath (~5 s) while the banner stays up (no white/pink flash, no blink-off). Keep existing footer badges and guidance.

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
- One-shot entrance (fade-in + settle), then a soft looping red-to-red breath (~5 s period) while the banner stays visible. Re-arm entrance when banner kind changes (connected ↔ unresponsive) or when banner becomes visible again after hide.
- Mouse blocking stays on the existing dimming film; the banner is paint/visual only (no new modal).

**Never:**
- Hard blink-off / white-mix / pink flash on either line (soft red-to-red breath is required).
- Showing this banner during Compare-only dimming.
- Showing either title when the connected device is unsupported (`UNKNOWN` footer detail).
- Using `SYNTH NOT CONNECTED` copy for the unresponsive case (or the reverse).
- Replacing or removing footer DEVICE badges / lock guidance strings.
- Global AffineTransform scaling of the main UI.

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Disconnect enter | `deviceDetected == false`, device-lock film on | Title `SYNTH NOT CONNECTED` + connected hint; entrance then soft 5 s breath | N/A |
| Unresponsive enter | Detected + `deviceMidiUnresponsive`, device-lock film on | Title `SYNTH NOT RESPONDING` + unresponsive hint; entrance then soft 5 s breath | N/A |
| Kind switch | Disconnect ↔ unresponsive while film stays up | Copy swaps; entrance pulse re-arms once | N/A |
| Still same lock | Same banner kind remains | Soft breath continues; no extra entrance re-arm | N/A |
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
- [x] `Source/GUI/Helpers/LockDimmingFilm.h` / `.cpp` -- Paint centered Orbitron title + smaller hint in skin alert red from kind; entrance fade/pulse on become-visible or kind change; soft 5 s red-to-red breath while visible; stop timer when hidden.
- [x] `Source/GUI/MainComponent.cpp` -- On `refreshLockDimmingFilm`, drive banner kind from policy + supply skin/colours; preserve hole / z-order / mouse block behaviour.
- [x] `CMakeLists.txt` -- Register any new `.cpp` only if a new translation unit is added (prefer extending existing film files).
- [x] `Tests/Unit/LockDimmingFilmPolicyTests.cpp` -- Cover disconnect / unresponsive / unsupported / Compare / healthy matrix for banner kind.

**Acceptance Criteria:**
- Given no synth detected, when the body dimming film appears, then a large red Orbitron `SYNTH NOT CONNECTED` and the connected hint are centered in the dimmed zone, with an entrance fade/pulse then a soft looping red-to-red breath (~5 s).
- Given a detected but MIDI-unresponsive synth under device lock, when the film is visible, then the title is `SYNTH NOT RESPONDING` with the chosen unresponsive hint (not the connected ports hint).
- Given Compare-only dimming on a supported responsive device, when the film is visible, then the banner is not shown.
- Given an unsupported Matrix-family device, when the film is visible, then the banner is not shown.
- Given the banner is already visible and the lock kind is unchanged, when time passes, then the soft breath continues (no hard blink-off / white-mix flash).
- Given footer DEVICE chrome, when this feature ships, then existing red badges and lock guidance strings remain unchanged.

### Review Findings

- [x] [Review][Patch] Renegotiate frozen Intent/Always/Never/AC to the shipped 5 s soft red-to-red breath (keep entrance, then looping pulse; drop “static / no looping flash”) — decision 2026-12-12: keep breath
- [x] [Review][Patch] Clear SYNTH FROM port label when conflict clears the id [Source/Core/PluginProcessorMidiPorts.cpp:248]
- [x] [Review][Patch] Ghost remembered port when label is empty (fallback display) [Source/GUI/Helpers/MidiPortComboPopulation.h:125]
- [x] [Review][Patch] Label→id fallback must not pick the first of several same-named devices [Source/Core/MIDI/MidiManagerPorts.cpp:42]
- [x] [Review][Patch] Add unit tests for ghost combo, endpoint combo match, maybeBackfillPortLabel, sanitize-keep-offline [Tests/Unit/MidiPortComboPopulationTests.cpp] [Tests/Unit/MidiPortStateCoherenceTests.cpp]
- [x] [Review][Defer] No automated test of refreshRememberedMidi* / ensureRememberedMidiPortsOpen orchestration — deferred: hardware/integration-heavy; isExactMidiIdentifierLive already unit-tested
- [x] [Review][Defer] No MainComponent shell test that banner kind is applied before show — deferred: already recorded; no editor-shell harness in Tests/
- [x] [Review][Defer] Dialog-style grey plate behind banner text — deferred: soft chrome beyond frozen title+hint stack; not an AC hard miss
- [x] [Review][Defer] MidiPortRoutingPropertyTests helpers omit port labels / remapped opened id — deferred: test-double drift; production setMidi*Port paths write labels

#### Rejected

- false — openPort / setMidi*Port token-reuse leaves a permanently dead handle — refreshRemembered* + ~2 s poll force close+open when the open id is not exact-live; smoke reconnect OK.
- false — SettingsMidiPage::refreshPortLists({}) drops ghosts in everyday use — editor always sets onPortListsRefreshRequested; constructor empty populate is overwritten by populatePortLists(remembered).
- false — Parent hide without LockDimmingFilm::setVisible leaves the entrance timer running — MainComponent shows/hides the film via setVisible; override stops the timer on hide.
- false — shouldClearDeadPortAfterReopen always returning false is a logic bug — intentional never-clear policy for power-cycle memory; pinned by unit tests.
- false — softAbortDeviceInquiryUnresponsive always reviveStaleOpenPortsIfAny is unintended — intentional revive for stale endpoint after silence; aligns with reconnect goal.
- false — Spec Change Log / review_loop_iteration / outdated triage note — fix would be editing the spec under review (rejected by triage rule).
- low (rejected) — Unused MidiDevicePresence.h include in MidiPortRememberedSelection.h — no everyday product harm; pure include hygiene.
- low (rejected) — revalidateOpenMidiPortsForUiRefresh comment vs ensureRemembered body — comment drift only; behaviour matches reconnect policy.
- low (rejected) — bannerFilmPaintsSettledAlertInkOutsideHoles name vs vivid-peak sample — test naming smell; assertion still guards paint ink.
- low (rejected) — shouldForceReopenForUiRefresh unused by production callers — still tested policy helper; not a product defect.
- low (rejected) — Endpoint-token equality untested for non-CoreMIDI identifier shapes — no demonstrated alternate format in this change; CoreMIDI path is what reconnect targets.

## Implementation Notes

Banner kind, copy, and the visual curve live in `LockDimmingFilmPolicy.h`. `LockDimmingFilm` paints the title and hint in the film's local centre after the hole clip, using `Skin::getBrandFontBold()` and FooterMessage error text (chart red fallback when Minimal ink would vanish on the film). Entrance: fade-in to vivid red then settle darker (~550 ms). Soft red-to-red pulse every 5 s while the banner stays up (no white mix / pink). Timer keeps running for the loop; hiding or kind off stops it. `MainComponent::refreshLockDimmingFilm` applies the kind before `setVisible(true)`. `LockDimmingFilm.cpp` is linked into `Matrix-Control_Tests`.

## Spec Change Log

- 2026-12-12 — Human renegotiation (code review): keep soft 5 s red-to-red breath after entrance; frozen Intent/Always/Never/AC/matrix updated (was one-shot then static / no looping flash).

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
- Standalone, Black skin, bright ambient: disconnect MIDI → `SYNTH NOT CONNECTED` obvious over body; header ports + footer still usable; soft red-to-red breath (no hard blink-off).
- Force / reproduce unresponsive path → `SYNTH NOT RESPONDING` + adapted hint (not the ports hint).
- Reconnect then disconnect again → entrance plays once each entry, then breath continues.
- Compare mode on connected synth → film without this banner.
