---
title: 'Update BMad method quick-reference for v7.2.1'
type: chore
ticket: ''
created: '2026-12-13'
status: built
baseline_revision: 'c171e66655dbd2dfe5e17233047918aebc50349b'
route: oneshot
route_source: pinned
risk: low
review: none
review_source: pinned
lenses_ran: []
review_loop_iteration: 0
context: []
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** The internal BMad quick reference still names install 6.12.4, `_bmad/_config/manifest.yaml`, and `/bmad-help` as the main orientation entry after the project moved to BMad 7.2.1.

**Approach:** Update only the install version line and the primary help entry points to `/bmad` / 7.2.1; leave the broader v6 catalogue rewrite for a later pass if needed.

</frozen-after-approval>

## Implementation Notes

- Oneshot smoke test after BMad v7.2.1 install; dirty tree accepted by user (option 1).
- Updated install banner, command-syntax line, catalogue “when unsure” / Anytime `/bmad` row, Recommendations #6, and footer date.
- Left the rest of the Phase 1–4 catalogue as-is (still documents many retired v6 skills) — out of this oneshot scope; noted in footer.
- Commit skipped: working tree also holds the full v7 upgrade WIP; Guillaume commits only on explicit request, and auto-committing would mix unrelated files.

## Verification

- [x] `rg -n '6\\.12\\.4|/bmad-help|_bmad/_config/manifest' Documentation/Devs/bmad-method.md` — no matches.
