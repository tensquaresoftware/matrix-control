---
title: 'CI docs-only tier (skip 3-OS matrix)'
type: 'chore'
created: '2026-11-30'
status: 'done'
route: 'oneshot'
review_loop_iteration: 0
context:
  - '{project-root}/CONTRIBUTING.md'
  - '{project-root}/.github/workflows/build-and-test.yml'
  - '{project-root}/Scripts/release/tests/test_build_and_test_workflow.py'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** Ready-for-review (and push) always run the full macOS + Windows + Linux matrix even when the PR or push only changes documentation and other non-build paths, wasting ~12 minutes (e.g. PR #59 docs FR).

**Approach:** Path-based CI tier `docs`: when every changed path matches a docs/non-build allowlist and label `ci-full` is absent, skip `build-and-test` entirely while still running `release-script-tests`, `quality-gate`, and a green `ci-success`. Draft/ready fast/full behaviour stays for any non-allowlisted path. `ci-full` still forces full. Same path rule applies on push to `main`.

**Decisions locked:**
1. Tier name `docs` — no `build-and-test` job (not macOS-only).
2. Allowlist (all changed paths must match; else not docs): `Documentation/**`, `README*`, `CHANGELOG*`, `LICENSE*`, `CONVENTIONS.md`, `_bmad/**`, `_bmad-output/**`, `.cursor/**`.
3. Anything else (including `Source/`, `Tests/`, `Tools/`, `Scripts/**`, `CMake*`, `.github/workflows/**`, root configs outside the allowlist) → existing draft=`fast` / ready-or-push=`full`.
4. Mixed doc+code → not docs (one non-allowlisted file is enough).
5. `ready_for_review` with docs-only → `docs`, not `full`.
6. `ci-success` must treat skipped `build-and-test` as OK when tier is `docs`.
7. Extract testable path/tier logic under `Scripts/ci/`; update workflow structure tests + CONTRIBUTING CI table/header comment.

</frozen-after-approval>

## Implementation Notes

- Extracted path/tier SSOT to `Scripts/ci/resolve_ci_tier.py` with unit tests under `Scripts/ci/tests/`.
- Workflow `resolve-ci-tier` now checkouts the repo, diffs changed paths (PR base…HEAD or push before…HEAD), calls the script, and sets `tier` + `matrix`.
- `build-and-test` skips when `tier == docs`; `ci-success` accepts skipped build only for that tier.
- Extended `run_script_tests.sh` / wiring tests to include `Scripts/ci/tests/`.
- Documented docs tier + allowlist in `CONTRIBUTING.md` and workflow header comments.
- Agent decisions: root-only globs for README/CHANGELOG/LICENSE (nested `README.md` is not docs-only); push-to-main uses the same docs filter; `CONTRIBUTING.md` added to allowlist as non-build root meta.
- Review patches: empty path list fail-closed to non-docs; drop soft-fail on base fetch; log changed paths + tier; docs/fast emit macOS-only matrix JSON; update CONTRIBUTING/CONVENTIONS pytest mirror paths.

## Review Triage Log

- Empty path list → docs (fail-open) — **high** — real; patched to fail-closed (`is_docs_only([])` false → full/fast).
- `git fetch … || true` then stale base — **medium** — real; patched (fetch must succeed + `rev-parse` check).
- No path/tier logging in resolve step — **medium** — real; patched (echo path list + resolved tier).
- `CONTRIBUTING.md` outside allowlist — **medium** — real; added to `DOCS_EXACT`.
- CONTRIBUTING table implied `ci-full` on push — **low** — real; wording patched (PR-only).
- Case-sensitive root globs — **low** — real but rare; documented case-sensitive; no case-folding (rejected further change).
- Structure tests missing path-collection asserts — **medium** — real; patched assertions.
- Missing draft+docs / empty / normalization tests — **medium** — real; patched.
- Docs tier still emitted 3-OS matrix JSON — **low** — real; patched (non-full → macOS-only JSON).
- CONVENTIONS/CONTRIBUTING pytest path lists omitted `Scripts/ci/tests/` — **medium** — real; patched.
