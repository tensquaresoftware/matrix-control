---
title: 'STRIG closed combo face grayed outside Unison'
type: 'bugfix'
created: '2026-12-09'
status: 'done'
route: 'oneshot'
review_loop_iteration: 0
context: []
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** Outside Unison, a patch can still hold STRIG (Oberheim Basic Patch / INIT). The popup already greys the STRIG item, but the closed combo face shows STRIG as a normal active choice — inconsistent UX that implies the single-trigger behaviour is live when it is not.

**Approach:** When Keyboard Mode ≠ Unison and the current value is STRIG, paint only the closed-face label with the Look disabled text colour. Keep the combo fully interactive (open, pick MTRIG, etc.). Do not rewrite STRIG→MTRIG on init/load. Leave the existing leave-Unison clear path untouched.

</frozen-after-approval>

## Implementation Notes

- Closed-face greying reuses existing `setItemEnabled` from `StrigUnisonGateHelper`: `ComboBox::paint` uses disabled text colour when the selected item id is disabled; chrome still follows `isEnabled()`.
- `ComboBoxControlPainter::ClosedStateArgs` gained `textEnabled` (label only). `HierarchicalComboBox` passes `textEnabled = enabled` (no gated items).
- Sole production `setItemEnabled` caller remains `StrigUnisonGateHelper`; helper calls `repaint()` after toggling STRIG enablement.
- Panels unchanged; construction still uses `clearIfCurrentStrig = false`; leave-Unison clear path untouched.
- `lint_touched.py` OK; `Unison Keyboard Mode Policy` unit tests 0 failures.
- Manual smoke: Basic Patch / INIT with KEYBOARD MODE = REASGN → ENV/LFO/RAMP trigger combos show grey STRIG text, openable, choosing MTRIG restores normal text; Unison + STRIG = normal text.

## Review Triage Log

- Blind: Missing automated closed-face gray test — **medium (defer)** — GUI paint; smoke documented; deferred-work entry added.
- Blind: Spec Implementation Notes empty / status mid-run — **false** — oneshot mid-state; filled and set `done` at finalize.
- Blind: Greying is generic for any disabled selected item / Hierarchical divergence — **low (rejected)** — only STRIG helper calls `setItemEnabled`; Hierarchical has no gated items; comment added in `ComboBox::paint`.
- Blind: `repaint()` redundant / load-order risk — **low (rejected)** — selection changes already repaint via attachment; helper repaint covers enablement-only toggles.
- Blind: No automated proof combo stays manipulable — **medium (defer)** — `canShowPopup` still requires `isEnabled()`; smoke covers open + choose MTRIG; same GUI-test defer family.
