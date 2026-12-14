---
title: 'Restore preferred audio interface on Standalone hot-plug'
type: 'feature'
created: '2026-12-12'
status: 'done'
route: 'dispatch'
baseline_commit: 'e1cd9fd27e07bf1817a009cf47c327b06392e693'
review_loop_iteration: 0
context:
  - '{project-root}/_bmad-output/implementation-artifacts/spec-audio-device-profiles.md'
  - '{project-root}/_bmad-output/implementation-artifacts/spec-synth-from-audio-input-persistence.md'
  - '{project-root}/_bmad-output/implementation-artifacts/spec-audio-safety-scene.md'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** In Standalone, when the preferred audio interface (e.g. Scarlett) is missing at launch and comes back later, the ADM change path only refreshes SYNTH FROM / missing-device None — it never reopens the remembered interface. Users stay on None or an OS fallback (e.g. BlackHole) until they re-pick manually.

**Approach:** On Standalone audio-device change (hot-plug), if the preferred `AudioDeviceProfiles` entry is available again and the live endpoints are still None or not that preferred identity, reopen it and apply its stored channels / rate / buffer — unless the voluntary lock flag is set. Preferred = newest `lastUsedUtcMs` among profiles with both Input and Output set (fall back to absolute newest if none are complete). Keep existing scene-safety for SYNTH FROM; do not invent listen-source from the profile. Restore must work with Settings open.

**Decisions:**
- Scope keeps the full single-goal spec (no split).
- Voluntary lock = persisted boolean in Standalone holder settings. Set only from Settings AUDIO explicit apply paths when preferred endpoints are currently listed and live identity is not preferred. Clear when preferred disappears, when preferred auto-restore succeeds, or when an explicit Settings apply lands back on preferred endpoints. Launch honors the same lock as hot-plug (quit→relaunch must not force preferred while lock is active). Do not set the flag from ADM-driven OS fallback.
- One-sided profiles (empty Input or Output) must not become the preferred tip over a complete pair: `findPreferredProfileIndex` prefers dual-endpoint newest; Settings capture of a one-sided setup does not bump `lastUsedUtcMs`.

## Boundaries & Constraints

**Always:**
- Preferred = absolute newest profile by `lastUsedUtcMs` in the full store (availability ignored when naming preferred).
- Auto-opening a non-preferred available device (launch best-available fallback) must not call `touchProfileLastUsed`, so the preferred tip stays the missing interface.
- Hot-plug restore reuses launch open/refine helpers (`makeSetupFromProfile`, `refineOpenedProfileSetup`, defer/retry if enumeration incomplete).
- After a successful preferred open, bump `lastUsedUtcMs` only for that preferred profile.
- Voluntary lock flag as decided above (persist, Settings-explicit set, clear on preferred missing or successful preferred restore).
- Standalone only; scene-safety keep/clear of `audioFromSourceId` unchanged (no silent remap; no profile-stored SYNTH FROM).
- Guard re-entrancy when `setAudioDeviceSetup` re-fires the change listener.

**Never:**
- Settings AUDIO UI / combo Look refactor; MIDI hot-plug expansion; Focusrite/Emagic soft-power heuristics.
- Parallel “favourite device” preference beside `AudioDeviceProfiles`.
- Aggressive restore that overrides an explicit user pick made while preferred was already available.
- Change first-run Criterion C / missing-device → None policy semantics.
- Plugin (non-Standalone) behaviour.

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Preferred returns after absence | Preferred endpoints were missing; current Input/Output are None or another device; preferred now listed; no voluntary lock | Open preferred + apply profile fields; then scene-safety refresh | If open fails, leave current setup; retry only via normal ADM/defer pattern |
| User locked other device | Preferred was listed; user explicitly selected BlackHole (or other); later ADM change | Stay on user choice; do not force preferred | N/A |
| Already on preferred | Live identity already matches preferred | No-op (no redundant reopen) | N/A |
| Incomplete enumeration | Device lists still empty / incomplete on change | Defer (do not treat as all-missing; do not restore yet) | Same incomplete-scan guard as None policy |
| Preferred still missing | Best absolute profile endpoints not in live lists | No preferred restore | Missing-device None policy may still run as today |
| SYNTH FROM after restore | Saved id bound to preferred Input and still in catalog | Keep; otherwise clear per scene-safety | Never invent id from profile |

</frozen-after-approval>

## Code Map

- `Source/Core/Audio/AudioDeviceProfiles.h` — Add pure helpers: identify absolute preferred index (`max lastUsedUtcMs`); decide whether hot-plug should restore given current identity, preferred availability, voluntary lock, incomplete lists. Reuse `areProfileEndpointDevicesAvailable`, `validateProfileAgainstCapabilities`, `doesOpenedDeviceFingerprintMatchProfileKey`. Do not change key v1 / XML schema attrs except if a new settings key is chosen outside profiles.xml.
- `Tests/Unit/AudioDeviceProfilesTests.cpp` (+ `CMakeLists.txt` only if a new test TU is added) — Cover pure restore/skip matrix rows; keep existing launch/LRU tests green.
- `Source/Core/Audio/StandaloneAudioInputRouterStandalone.cpp` (+ `.h` / `Detail.h` / `.cpp` / `Stubs.cpp`) — Factor shared “open profile + refine” used by launch and hot-plug; stop `touchProfileLastUsed` on non-preferred launch fallback; add `tryRestorePreferredAudioDeviceProfileOnDeviceChange` (or equivalent) with re-entrancy guard; optional short defer/retry if incomplete at change time.
- `Source/GUI/PluginEditorAudio.cpp` — In `changeListenerCallback`, after missing-device None policy and before `refreshAudioFromCombo`, invoke Standalone preferred restore (Standalone only).
- `Source/GUI/Settings/AudioDeviceSetupSync.*` / `SettingsAudioPage*.cpp` — Set/clear voluntary lock on explicit user apply (`applySetupFromUi`, driver-type change, channel apply) when preferred is listed; do not treat ADM-driven OS fallback as lock.
- `Source/Standalone/MatrixControlStandaloneApp.cpp` — Keep launch schedule order; no product change beyond shared helper behaviour (no lastUsed bump on fallback).
- `_bmad-output/implementation-artifacts/deferred-work.md` — After delivery, append/close-out note for the audio half of “Remember preferred audio interface… on hot-plug” (MIDI half stays deferred).

**Do not change:** profile key equality semantics; first-run skip of launch restore; scene-safety predicates except call-order; Core→GUI dependency direction.

## Tasks & Acceptance

**Execution:**
- [x] `Source/Core/Audio/AudioDeviceProfiles.h` — Add pure preferred-index + hot-plug decision helpers (and any tiny structs/inputs they need) — SSOT for restore vs skip
- [x] `Tests/Unit/AudioDeviceProfilesTests.cpp` — Unit-test the I/O matrix pure decisions — lock product rules without hardware
- [x] `Source/Core/Audio/StandaloneAudioInputRouterStandalone.cpp` (+ API/stubs) — Shared open/refine; no lastUsed bump on non-preferred auto-open; hot-plug try-restore + re-entrancy / incomplete defer — Standalone behaviour
- [x] `Source/GUI/PluginEditorAudio.cpp` — Wire hot-plug try-restore into ADM change before SYNTH FROM refresh — always-on listener
- [x] `Source/GUI/Settings/AudioDeviceSetupSync.*` / `SettingsAudioPage*.cpp` — Record voluntary lock only on explicit user device apply while preferred listed — prevent steal
- [x] `_bmad-output/implementation-artifacts/deferred-work.md` — Point/update the deferred “preferred audio… hot-plug” concern after ship — traceability

**Acceptance Criteria:**
- Given preferred Scarlett was newest in profiles and absent at launch (None or non-preferred live), when Scarlett appears and the user did not lock another device while Scarlett was listed, then Standalone opens Scarlett and applies that profile’s channels/rate/buffer without manual Settings action.
- Given Scarlett is already listed and the user explicitly selects BlackHole, when further ADM changes occur, then Standalone stays on BlackHole.
- Given a successful preferred restore, when SYNTH FROM is still valid for that Input identity and catalog, then it is kept; otherwise it is cleared per existing scene-safety (never invented from the profile).
- Given unit tests for the pure decision helper, when the test category runs, then all new and existing AudioDeviceProfiles cases pass.

### Review Findings

- [x] [Review][Patch] Launch must honor voluntary lock (do not reopen preferred / clear lock when lock is active) [`Source/Core/Audio/AudioDeviceProfiles.h` `planLaunchProfileOpen`] — Decision 1→2 (2026-12-12): quit→relaunch keeps the locked non-preferred choice; align launch with hot-plug. Update unit `launchPlan_opensPreferredWithTouchWhenListed` (and add a locked case) accordingly.
- [x] [Review][Patch] Clear voluntary lock when explicit Settings apply leaves live identity on preferred endpoints [`Source/Core/Audio/StandaloneAudioDeviceProfileRestore.cpp` `recordExplicitAudioDeviceChoice`] — Decision 2→1 (2026-12-12): successful preferred re-apply writes lock false; extend pure helper / HotPlug tests so set vs clear is covered.
- [x] [Review][Defer] Hardware smoke Scarlett off→launch→on + voluntary BlackHole lock — deferred: already recorded; required before merge-ready claim
- [x] [Review][Defer] Hot-plug retry window may be too short for slow USB — deferred: already recorded; settle with smoke
- [x] [Review][Defer] Failed preferred-open revert ignores `setAudioDeviceSetup` failure — deferred: already recorded; rare double-failure
- [x] [Review][Defer] Launch timer vs hot-plug restore uncoordinated double-open — deferred: already recorded; rare overlap window
- [x] [Review][Defer] Fingerprint-mismatch refine reports success without applying profile fields — deferred: already recorded; pre-existing launch refine behaviour
- [x] [Review][Defer] Repeated scanForDevices / profiles.xml on ADM change — deferred: already recorded; optimisation
- [x] [Review][Defer] Static preferred-restore / launch timers not stopped at shutdown — deferred: already recorded
- [x] [Review][Defer] Coalesced fast unplug/replug may leave voluntary lock set — deferred: already recorded; needs live ADM evidence
- [x] [Review][Defer] Editor ADM path never calling preferred restore would keep unit tests green — deferred: orchestration left to Standalone smoke; no PluginEditor harness in this repo style
- [x] [Review][Defer] Settings `userInitiated` / `recordExplicitAudioDeviceChoice` call sites unpinned by tests — deferred: same smoke / Settings harness boundary
- [x] [Review][Defer] Launch `touchLastUsed` pass-through into `openProfileAndRefine` untested at runtime — deferred: pure `planLaunchProfileOpen` covered; runtime consumer left to smoke

#### Rejected

- incomplete-scan helper ≠ None-policy both-lists-empty only — false: Build intentionally added empty-driver incomplete; one-sided empty → missing is documented product behaviour
- `userInitiated` default `true` footgun — low: every production Settings sync passes the flag explicitly; changing the default is speculative
- `isProfileKeyAbsolutePreferred` full `keysMatch` vs name-only live identity — low: channel-count drift without a Settings apply is rare; non-user path skips capture rather than demoting the tip
- missing `findPreferredProfileIndex` equal-timestamp tie-break unit — low: same `>=` rule as best-available; everyday impact negligible
- Code Map / Verification Commands drift vs Implementation Notes — false: fix would be editing tracking prose under review (already rejected in Build triage)
- deferred-work “audio half resolved” overstates done-ness — false: original hot-plug concern is closed; residuals are separate deferred bullets

## Implementation Notes

- Pure SSOT in `AudioDeviceProfiles.h`: `findPreferredProfileIndex` (newest dual-endpoint pair, else absolute newest; `>=` tie-break like best-available), `lastUsedUtcMsForProfileCapture` / `shouldBumpLastUsedOnProfileCapture` (one-sided capture keeps stamp), `classifyProfileAvailability`, `decidePreferredProfileHotPlugRestore`, `shouldSetVoluntaryLockOnExplicitApply`, `shouldTouchProfileLastUsedAfterAutoOpen`. Lock key `preferredAudioDeviceVoluntaryLock` lives in Standalone holder settings (not `profiles.xml`).
- Tests: new `Tests/Unit/AudioDeviceProfilesHotPlugTests.cpp` (unit name `AudioDeviceProfilesHotPlug`, still selected by the `AudioDeviceProfiles` substring filter) — split from `AudioDeviceProfilesTests.cpp` to stay under the 400-useful-line gate.
- Standalone: launch + hot-plug profile restore moved to new TU `StandaloneAudioDeviceProfileRestore.cpp` (router TU was at the file-size gate); shared `openProfileAndRefine` used by both. `collectAvailableDeviceNames` / `persistHolderAudioSetup` exposed via `StandaloneAudioInputRouterInternal.h` (Standalone target only).
- Launch: opens best available as before but bumps `lastUsedUtcMs` only when that profile is the absolute preferred; releases the lock when preferred is missing; clears it after opening preferred. When the voluntary lock is active, skips force-opening the preferred (quit→relaunch leaves the locked non-preferred choice alone).
- Hot-plug (`tryRestorePreferredAudioDeviceProfileOnDeviceChange`, called from the editor ADM listener after missing-device None and before SYNTH FROM refresh): re-entrancy flag; skipped for the whole first-run Criterion C session; incomplete scan → bounded retry timer (800/1600/3200 ms); open failure or null device → revert to the previous setup, remember the device-list signature so the revert's own change message does not loop, and retry via the same bounded timer. Success touches only the preferred and clears the lock.
- Lock: `recordExplicitAudioDeviceChoice()` after a successful Settings AUDIO apply (`applySetupFromUi` when opened, `applyChannelPair` when applied, after driver-type change); set when the preferred is listed and live ≠ preferred; clear when the preferred is listed and live = preferred. A different driver type neither restores nor releases the lock via this path.
- Review fixes (2026-12-12): incomplete scan = unknown driver type or both lists empty (one-sided empty → missing); failed-list signature cleared whenever no restore is due and after the retry series is exhausted; pure `planLaunchProfileOpen` and `shouldAttemptPreferredProfileRestore`; Settings sync takes `userInitiated` — non-user changes (OS fallback, hot-plug, snap-back, page open) only capture when the live key is the absolute preferred.
- AUDIO FROM continuity (post-smoke): on missing-device / None, `suspendAudioFromForDeviceAbsence` stashes `audioFromSuspendedSourceId` + bound Input in APVTS (does not invent from the device profile). Revive via `tryReviveSuspendedAudioFrom` only when current Input identity matches the stash and the source id is still in the live catalogue. Wired from: editor ADM change (after preferred restore + catalog refresh), editor attach (`restoreAndWireHeader`), and successful launch profile open. Explicit NO INPUT clears the stash; empty `setAudioFromSourceId({})` does not. Pure predicates live in `SceneAudioSafety.h` with unit coverage in `SceneAudioSafetyTests`.
- Verification: `Matrix-Control_Tests` (full suite 0 failures; `AudioDeviceProfiles` filter 0 failures), Standalone + VST3 + AU Debug link, `lint_touched.py` OK. Hardware smoke Scarlett off→on OK (Settings open/closed) after tip dual + suspend/revive.

## Spec Change Log

- 2026-12-12 code review: launch honors voluntary lock; explicit Settings apply on preferred clears lock (decisions 1→2, 2→1).
- 2026-12-14 smoke KO: preferred tip stolen by one-sided BlackHole; preferred = newest complete pair + capture does not bump lastUsed on one-sided setups (option 2).
- 2026-12-14 smoke KO: AUDIO FROM stayed NO INPUT after Scarlett return; suspend on absence + revive when bound Input + catalogue match (NO INPUT cancels stash).
- 2026-12-14 code review: also tryRevive on editor attach and after launch restore (decision option 2); HotPlug tests cover output-only tip steal and all-one-sided newest fallback.

## Review Triage Log

- Blind: lock set before apply / on rate-buffer / while on preferred — medium — patched (record after successful apply; lock only when preferred listed and live identity differs).
- Blind: lock redundant with LRU capture — false — explicit BlackHole pick still needs the lock when capture is skipped or delayed; after patch, capture on user apply bumps LRU and lock still covers non-capture paths.
- Blind/Edge/VG: Settings ADM capture demotes preferred tip — medium — patched (`userInitiated` + skip non-preferred auto-capture).
- Blind: Settings open double restore (hot-plug then identity restore) — low — rejected (everyday impact unlikely; fix would add cross-listener coordination).
- Blind/Edge: failed-list signature stuck forever after retries / unplug-replug — high — patched (clear when not restoring; clear async after retry exhaust).
- Blind/Edge: retry budget short / silent for slow interfaces — medium — deferred (hardware-dependent; smoke may settle whether 800/1600/3200 ms is enough).
- Blind/Edge: async re-entrancy ScopedValueSetter ineffective — medium — patched indirectly via signature/gate helpers; sync flag still blocks nested sync entry only (documented by gate tests).
- Blind: launch timer and hot-plug retry uncoordinated double-open — low — deferred (audible glitch risk only if Scarlett appears during launch series; rare).
- Blind/Edge: revert after failed open ignores setAudioDeviceSetup failure — medium — deferred (needs holder harness / smoke; rare double-failure).
- Blind: fingerprint mismatch reports success without applying profile fields — low — deferred (pre-existing launch refine behaviour; AC still opens preferred endpoints).
- Blind: incomplete-scan logic duplicated vs None policy / one-sided empty forever — high — patched (both-empty or unknown driver only).
- Blind: message-thread scan/disk cost multiplied — low — deferred (optimisation; no functional break).
- Blind: static retry timer not stopped at shutdown — low — deferred (same pattern as existing launch timer).
- Blind: missing unit cases / no runtime orchestration tests — medium — patched (launch plan, restore gate, half-match, single-endpoint, capture gate added).
- Blind: spec/Code Map/deferred notes drift / Luthier sidecar — false — reject (fix would be editing this build's tracking prose / out of product harm).
- Edge: lock recorded before apply then apply fails — medium — patched (record only after success).
- Edge: driver-type lock evaluated on old lists — medium — patched (record after setCurrentAudioDeviceType).
- Edge claim: fast unplug/replug never observes kMissing so lock survives — maybe-false — deferred (needs live coalescing evidence; clear-on-missing still runs when a missing callback is observed).
- VG: launch don't-bump wiring untested — medium — patched (`planLaunchProfileOpen` + tests).
- VG: hot-plug orchestration untested — medium — patched (pure restore gate + tests; device-manager revert/timer left to smoke).
- VG: half-matching / single-endpoint decision gaps — medium — patched (new hot-plug cases).
- Code-review 2026-12-12 Blind/Acceptance: launch ignores voluntary lock across quit→relaunch — high — decision 1→2 → patched (planLaunchProfileOpen skips preferred while lock active; tests updated).
- Code-review 2026-12-12 Blind: voluntary lock never cleared on explicit preferred re-apply in Settings — medium — decision 2→1 → patched (shouldClearVoluntaryLockOnExplicitApply + recordExplicit clear path).
- Code-review 2026-12-12 VG: editor / Settings / launch touchLastUsed wiring untested at call sites — medium — deferred (smoke boundary; appended to deferred-work).
- Code-review 2026-12-12 re-confirm: smoke, retry window, revert failure, launch/hot-plug overlap, fingerprint refine, scan cost, static timers, coalesced lock — deferred (already recorded).
- Code-review 2026-12-12 Blind/Acceptance incomplete-scan vs None policy / defaults / keysMatch / tie-break / tracking prose / deferred-work overstatement — false or low rejected.

## Design Notes

Preferred tip must survive launch fallback: today `applyAvailableAudioDeviceProfileAtLaunch` can open BlackHole and `touchProfileLastUsed`, which would make BlackHole the absolute preferred and break “Scarlett returns → select Scarlett”. Auto-apply of a non-preferred profile must open audio if needed but leave Scarlett as the tip until the user (or a successful preferred restore) intentionally bumps LRU.

Golden sequence (no voluntary lock):
1. Store newest = Scarlett; power off Scarlett; launch → None or BlackHole without bumping Scarlett off the tip.
2. Power on Scarlett → ADM change → decision says restore → open Scarlett + refine + touch Scarlett lastUsed.
3. User later picks BlackHole while Scarlett listed → lock set → Scarlett power cycle must not steal.

## Verification

**Commands:**
- `cmake --build --preset macos-debug-arm64 --target Matrix-Control_Tests` -- expected: build succeeds
- `./Builds/macOS/ARM/Debug/Matrix-Control_Tests_artefacts/Debug/Matrix-Control_Tests --category AudioDeviceProfiles` -- expected: 0 failures
- `python3 Scripts/quality/lint_touched.py` -- expected: exit 0 on touched C++ under Source/ and Tests/

**Manual checks (if no CLI):**
- Standalone smoke: Scarlett off → launch (None or BlackHole) → Scarlett on → auto return to Scarlett + profile + AUDIO FROM revived; Settings open or closed during hot-plug OK; then with Scarlett on, pick BlackHole in Settings → stay on BlackHole after a device-list change; confirm AUDIO FROM not invented from the profile.
- Launch with Scarlett already present and a leftover AUDIO FROM stash → editor attach (or launch restore) revives when Input + catalogue still match; explicit NO INPUT cancels revive.

## Code Review

### 2026-12-14
Code review complete. 0 `decision-needed`, 4 `patch`, 0 `defer`, 10 rejected. Decision 2026-12-14: option 2 (tryRevive on attach / after launch restore). Scope: uncommitted working tree vs `15976ea1` (post-smoke tip dual + AUDIO FROM suspend/revive).

- [x] [Review][Patch] Stash persists in APVTS and revive runs only on ADM change — also call tryRevive on editor attach / after launch restore (decision 2026-12-14 → option 2); keep clear on explicit NO INPUT [`Source/GUI/PluginEditorUiConstruction.cpp` `restoreAndWireHeader`; `StandaloneAudioDeviceProfileRestore.cpp` launch open]
- [x] [Review][Patch] AUDIO FROM suspend/revive missing from spec SSOT (Implementation Notes / Change Log / AC wording) [`_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`]
- [x] [Review][Patch] Preferred/capture tests miss empty-Input one-sided and multi one-sided fallback [`Tests/Unit/AudioDeviceProfilesHotPlugTests.cpp`]
- [x] [Review][Patch] Misleading comment — empty setAudioFromSourceId does not wipe stash [`Source/Core/PluginProcessorAudio.cpp` `suspendAudioFromForDeviceAbsence`]

#### Rejected
- Settings-open restore has no new code/AC — false: inherited ADM restore; Scarlett smoke with Settings open/closed OK
- Spec Boundaries/Code Map absolute preferred contradict dual Approach — rejected: fix would edit frozen intent/Boundaries
- Comments/API names still say absolute preferred — low: naming drift only; helpers already dual-first
- Revive test never asserts empty suspendedBound — low: minor matrix hole
- Empty selection paths diverge (combo clears stash, setAudioFromSourceId does not) — false: intentional per decisions
- findPreferred_picksAbsoluteNewestIgnoringAvailability name stale — low cosmetic
- Absence with sourceId but empty bound clears without stash — false: safe revive impossible without bound
- Full store + first one-sided capture lastUsed 0 then LRU-evicted — low/rare; skip-upsert adds complexity
- Intent Settings-open surface vs doc-only — false: same as smoke-validated inherited path
- Intent AC vs suspend/revive thickness alone — folded into patch SSOT (R20→F1); not a separate code defect
