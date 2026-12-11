---
title: 'Patch Mutator live seed and disabled-module overlay'
type: 'feature'
created: '2026-12-11'
status: 'done'
route: 'oneshot'
review_loop_iteration: 0
context: []
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** After MUTATE, manual edits are discarded on the next MUTATE because the engine reseeds from the selected history `result`. Disabled recipe modules feel frozen in the UI but still snap back to that history photo — working against sound-designer flow.

**Approach:** MUTATE always seeds from the live patch (what the user hears). Store that live seed as `parentSnapshot`. RETRY still reloads the stored parent, then overlays current live bytes for disabled modules before each diversity attempt. Enabled modules may still mutate from the live/parent seed; disable a module to freeze it.

</frozen-after-approval>

## Implementation Notes

- MUTATE seeds from `*patchModel_` (live); INITIAL snapshot / export basename freeze use that same live seed on first mutate.
- `MutationAlgorithm::copyDisabledModuleBytesFrom` overlays non-eligible int/choice descriptors (offset >= 8) from live; used on every RETRY diversity attempt.
- Diversity compare overlays live disabled bytes onto `previousResult` first so frozen tweaks do not fake diversity.
- `MutatorActionHandler` flushes pending HISTORY audition debounce before MUTATE/RETRY so selection is in live before seeding.
- HELP + CHANGELOG updated; manuals/beta walkthrough deferred.
- D-083 decision log + mutation-algorithm-spec §5 amended (2026-12-11).

## Review Triage Log

- Debounce race MUTATE vs HISTORY — high → patch (flush before mutate/retry)
- Diversity inflated by disabled overlay — medium → patch (overlay previousResult before compare)
- Stored parent omits overlay — false (validated: parent = live seed at MUTATE; overlay each RETRY)
- Overlay descriptor completeness / non-module bytes — maybe-false → defer (same catalog as algorithm)
- Thin unit coverage of overlay edges — low → defer
- Tests "setup then assert" — low → rejected (still assert parent equals live seed)
- Empty oneshot spec shell — low → patch (notes + triage filled)
- Spec wording tension input vs live — low → defer
- Manuals/beta guides not updated — medium → defer
- HELP jargon / length — low → patch (Retry wording softened)
- resolveAuditionBuffer comment — low → patch (already updated in engine header)

### Review Findings

- [x] [Review][Patch] Handler MUTATE/RETRY flush has no regression test — added `mutate_flushesPendingHistoryAudition` / `retry_flushesPendingHistoryAudition`
- [x] [Review][Patch] Compare does not cancel/flush pending HISTORY audition — `handleCompare` now `cancel()`s pending debounce
- [x] [Review][Patch] Handler header still calls history flush a unit-test-only seam — comment updated for production MUTATE/RETRY flush
- [x] [Review][Defer] PRD FR-55/FR-56 and Patch Mutator addendum still describe pre-amendment D-083 seed semantics — deferred: planning SSOT hygiene after oneshot; D-083 log already amended
- [x] [Review][Defer] Manuals and beta §14 omit live-seed / disabled-freeze walkthrough — deferred: already logged for this oneshot
- [x] [Review][Defer] No test for diversity `previousForCompare` overlay — deferred: expand RETRY diversity coverage later
- [x] [Review][Defer] No test for disabled-module choice overlay — deferred: same overlay edge suite

#### Rejected

- resolveAuditionBuffer still documents old MUTATE seed — false: header already says History audition / Compare only; MUTATE uses live
- CHANGELOG missing dated `[1.0.0-beta.4]` section — false: mid-dev bump keeps bullets under Unreleased until tag (CONTRIBUTING)
- isPending() can miss queued callback — false for this change: Mutator path flushes `pending_` directly; no Mutator gate on `isPending()`
- README parenthetical still beta.3 silk-screen story — low: not worth rewriting status prose in this review
- Beta guide version still 1.1 — low: version bump hygiene, not product risk
- MUTATE HELP omits explicit freeze wording — low: module toggles already spell freeze; not everyday harm
