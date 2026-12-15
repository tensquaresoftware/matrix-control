---
title: 'Settings Unsaved mutations warn policy'
type: feature
ticket: ''
created: '2026-12-15'
status: built
baseline_revision: 'c130b05897b315c9fe9d3ced283c09fdc3b8079e'
route: full
route_source: auto
risk: medium
review: quick
review_source: pinned
lenses_ran:
  - quick
review_loop_iteration: 0
context:
  - Source/Core/Services/MutatorDeleteWarningPolicy.h
  - Source/Core/Services/UnsavedEditWarningPolicy.h
  - Source/Core/PluginProcessorGates.cpp
  - _bmad/custom/ascii-display-strings.md
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** Settings → Patch Mutator has no policy for the leave-context **Unsaved mutations** dialog. **Unsaved state** (Patch) and **Delete warning** (Patch Mutator) do not control it, so expert users on NEVER WARN still get blocked when changing patch with non-empty mutation history.

**Approach:** Add Settings → Patch Mutator → **Unsaved mutations** (ALWAYS WARN / NEVER WARN, default ALWAYS), placed between **Delete warning** and **Mutation history**. NEVER WARN skips the history gate and proceeds like Discard (history clear still deferred to successful load). Ship user manuals (EN/FR), beta test guides (EN/FR), regenerated PDFs, and CHANGELOG with the feature.

**Success signal:** With history non-empty and policy NEVER WARN, patch navigation proceeds with no Unsaved mutations dialog; ALWAYS WARN keeps today's modal. Docs and Settings UI name the option **Unsaved mutations**.

## Boundaries & Constraints

**Always:**
- ASCII-only display strings in `PluginDisplayNames` (no em dash / fancy punctuation in UI copy).
- Mirror persistence pattern of Delete warning (`apvts.state` property, default ALWAYS WARN).
- Settings row order: Delete warning → Unsaved mutations → Mutation history (Defrag).
- NEVER WARN on Unsaved mutations must not change Delete warning or Patch Unsaved state behaviour.
- History empty → still silent (no modal), regardless of policy.

**Never:**
- Do not merge this policy into Patch **Unsaved state** or reuse Delete warning's property.
- Do not add "Don't ask again" on the Unsaved mutations modal in this change.
- Do not change mutation algorithm / silence calibration.
- Do not expand beta guides to cover Delete warning checklist gaps beyond this feature.
- Do not touch Getting Started unless it already documents these Settings rows (it does not).

## I/O & Edge-Case Matrix

| ID | Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----|----------|--------------|---------------------------|----------------|
| UM-01 | Default warn | History non-empty, policy default/ALWAYS, navigate away | Unsaved mutations modal; Cancel aborts; Discard/Export paths unchanged | Message-thread guard unchanged |
| UM-02 | Never warn | History non-empty, policy NEVER WARN, navigate away | No modal; proceed (same as Discard for clear-on-load) | N/A |
| UM-03 | Empty history | rootCount == 0, any policy | No modal; proceed | N/A |
| UM-04 | Persist | Set NEVER WARN, reload session | Combo + gate honour NEVER WARN | Missing property → default ALWAYS |
| UM-05 | Orthogonal | NEVER WARN Unsaved mutations; ALWAYS Delete warning | Delete still prompts; leave-gate silent | N/A |

</frozen-after-approval>

## Code Map

- `Source/Core/Services/MutatorDeleteWarningPolicy.h` -- template for new `MutatorUnsavedMutationsWarningPolicy.h` (`shouldPrompt` ≠ NEVER).
- `Source/Shared/Definitions/PluginIDs.h` -- add `kUnsavedMutationsPolicy` + `UnsavedMutationsPolicy` enum beside Delete warning.
- `Source/Shared/Definitions/PluginDisplayNames.h` -- label `UNSAVED MUTATIONS` (ASCII).
- `Source/GUI/Settings/SettingsPanel.{h,cpp,Setup.cpp}` -- combo between delete warning and defrag; populate ALWAYS/NEVER; look/visibility/layout.
- `Source/GUI/PluginEditorSettings.cpp` -- normalize, bind, persist like delete warning.
- `Source/Core/PluginProcessorClipboard.cpp` + `PluginProcessor.h` / `PluginProcessorConstruction.cpp` -- `initializeUnsavedMutationsPolicyProperty`.
- `Source/Core/PluginProcessorGates.cpp` -- `confirmPatchContextChangeGate`: after non-empty history check, if `!shouldPrompt(policy)` return true before modal.
- `Tests/Unit/` -- policy unit tests (mirror DirtyPatchTracker / Delete patterns); extend gate tests if a headless path can assert skip (prefer Core policy + existing history-gate harness).
- `CHANGELOG.md` -- Unreleased or beta.4 bullet.
- `Documentation/Users/Manuals/Source/en.typ` + `fr.typ` -- §15 link gate to Settings; §20 PATCH MUTATOR tab; §21 remembering settings if listed.
- `Documentation/Users/Manuals/compile-en.sh` + `compile-fr.sh` -- regenerate PDFs into `Documentation/Users/Manuals/PDF/`.
- `Documentation/Users/Beta/Matrix-Control-Beta-Test-Guide.txt` + `Guide-de-tests-beta.txt` -- §17.2 (+ §14.2 if needed) ALWAYS/NEVER for Unsaved mutations.

## Tasks & Acceptance

**Execution:**
- [x] `Source/Core/Services/MutatorUnsavedMutationsWarningPolicy.h` -- add `shouldPrompt` policy helper -- Core SSOT for gate skip.
- [x] `Source/Shared/Definitions/PluginIDs.h` + `PluginDisplayNames.h` -- property, enum, label `UNSAVED MUTATIONS`.
- [x] `Source/GUI/Settings/SettingsPanel.*` -- insert combo row between Delete warning and Mutation history.
- [x] `Source/GUI/PluginEditorSettings.cpp` + processor init -- bind/persist/default ALWAYS WARN.
- [x] `Source/Core/PluginProcessorGates.cpp` -- honour NEVER WARN before history modal (Discard-equivalent proceed).
- [x] `Tests/Unit/` -- cover UM-01..UM-05 at policy (± gate) level; register in `Tests/CMakeLists.txt` if new file.
- [x] `CHANGELOG.md` + manuals EN/FR typ + compile PDFs + beta guides EN/FR -- document the option and NEVER WARN behaviour.

**Acceptance Criteria:**
- UM-A1: WHEN Settings → Patch Mutator shows rows, the order shall be Delete warning, Unsaved mutations, Mutation history.
- UM-A2: WHEN Unsaved mutations is NEVER WARN and mutation history is non-empty, changing patch shall not show the Unsaved mutations dialog and shall proceed.
- UM-A3: WHEN Unsaved mutations is ALWAYS WARN (or unset/default) and history is non-empty, the existing Unsaved mutations dialog shall still appear.
- UM-A4: WHEN Unsaved mutations is NEVER WARN, Delete warning and Patch Unsaved state policies shall behave unchanged.
- UM-A5: WHEN the session is reloaded, the Unsaved mutations policy shall restore from plugin state.
- UM-A6: WHEN manuals and beta guides are updated, EN and FR shall describe Unsaved mutations ALWAYS/NEVER and regenerated EN/FR PDFs shall match the typ sources.

## Implementation Notes

- Implemented Unsaved mutations policy end-to-end (Core helper, Settings row between Delete warning and Mutation history, gate skip in `confirmPatchContextChangeGate`, persistence init, EN/FR manuals + beta guides + CHANGELOG).
- Lint refactor: shared `restoreWarnPolicyCombo` / `bindWarnPolicyCombo` in `PluginEditorSettings.cpp` and `styleRow` in `SettingsPanelSetup.cpp` (behaviour-preserving, to stay under quality gate).
- Unit tests cover UM-01..UM-05 via policy + simulated gate branch; real `PluginProcessor` gate not linked in test binary.
- Manual PDFs regenerated via compile scripts; PDFs gitignored — typ sources are tracked.

## Plan Change Log

## Review Triage Log

- 2026-12-15 quick: high=0 medium=0 low=0 false=5 maybe-false=0; patched=1 rejected-low=3
  - UM-A4/UM-05 Delete warning not asserted in orthogonal test — verdict: medium → route: patch — evidence: product policies are separate; test lacked `MutatorDeleteWarning::shouldPrompt`; fixed by adding asserts.
  - UM-04 persist / default not covered by state round-trip — verdict: low — rejected (full APVTS serialize round-trip is more than a direct fix; helper + `getProperty(..., kDefault)` already covers missing property).
  - UM-A5 session reload untested — verdict: false — evidence: same pattern as Delete warning; gate uses `getProperty` default ALWAYS; saved NEVER WARN lives in `apvts.state` like other settings.
  - UM-A6 PDFs not in diff — verdict: false — evidence: EN/FR user-manual PDFs mtime 2026-12-15 21:35 after compile scripts.
  - Plan execution checkboxes still open — verdict: false — evidence: plan-file hygiene only, no code defect; tasks ticked at built.
  - History-gate simulation fidelity / combined leave-gate untested — verdict: low — rejected (would need PluginProcessor in test binary; mirrors existing history-gate harness limits).
  - Post-restore property seeding nuance — verdict: false — evidence: mirrors Delete warning; missing key still ALWAYS via gate default.
  - CONVENTIONS AAA style in new tests — verdict: low — rejected (cosmetic rewrite not warranted for this change).

## Design Notes

Reuse Delete warning wiring end-to-end; only the gate call site differs (`confirmPatchContextChangeGate` instead of delete confirm).

```cpp
// After rootCount() > 0 check:
if (! Core::MutatorUnsavedMutationsWarning::shouldPrompt(policy))
    return true; // proceed; clear still deferred to onPatchLoaded
```

Label: `UNSAVED MUTATIONS`. Property id: `settingsMutatorUnsavedMutationsPolicy` (parallel to `settingsMutatorDeleteWarningPolicy`).

## Verification

**Commands:**
- `python3 Scripts/quality/lint_touched.py` -- expected: pass on touched C++ under Source/ and Tests/
- Build + run focused unit tests covering the new policy / gate skip -- expected: green
- `Documentation/Users/Manuals/compile-en.sh` and `compile-fr.sh` -- expected: PDFs refresh without error

**Manual checks (if no CLI):**
- Standalone: MUTATE once → Settings Unsaved mutations NEVER WARN → change Matrix-1000 patch → no Unsaved mutations modal; set ALWAYS WARN → modal returns.
- Delete one history entry with Delete warning ALWAYS → still confirms.
- Patch Unsaved state NEVER WARN still independent of history gate when history empty vs non-empty.

## Code Review

### 2026-12-15
**Code review complete.** 0 `decision-needed`, 7 `patch`, 0 `defer`, 7 rejected. Decision resolved 2026-12-15: option 1 → patch.

- [x] [Review][Patch] Beta §14.2: soften “no silent loss” to when dialogs appear, and add NEVER WARN expected-silence line (decision: option 1) [Documentation/Users/Beta]
- [x] [Review][Patch] Persist/restore of Unsaved mutations policy not covered by tests (UM-A5 / UM-04) [Tests/Unit/MutatorUnsavedMutationsWarningPolicyTests.cpp]
- [x] [Review][Patch] Orthogonality test does not exercise Unsaved mutations NEVER WARN against other policies (UM-A4) [Tests/Unit/MutatorUnsavedMutationsWarningPolicyTests.cpp:~86]
- [x] [Review][Patch] Manual §15 still describes wrong choices for the leave-patch Unsaved mutations box [Documentation/Users/Manuals/Source/en.typ:~869]
- [x] [Review][Patch] French Settings copy “NEVER WARN la supprime” should match “skips the box” [Documentation/Users/Manuals/Source/fr.typ:~1134]
- [x] [Review][Patch] CHANGELOG “saved with the session” ambiguous vs Settings persistence [CHANGELOG.md]
- [x] [Review][Patch] Beta §14.2 lacks NEVER WARN checklist line for Unsaved mutations [Documentation/Users/Beta]

Rejected:
- R8 stacked leave-gates docs — false: intent requires independence, not a stacking tutorial.
- R9/R15 PDFs absent from diff — false: PDFs gitignored; local mtime 2026-12-15 21:35.
- R12 UM-A1 row order untested — low rejected: smoke covers order; GUI layout unit test is extra complexity.
- R13 live PluginProcessor/modal untested — false: accepted Core + simulation limit.
- R14 deferred clear-on-load unasserted — false: same accepted limit.
