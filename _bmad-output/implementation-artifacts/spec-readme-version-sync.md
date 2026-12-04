---
title: 'Sync README Current status version with CMake'
type: 'chore'
created: '2026-12-04'
status: 'done'
route: 'oneshot'
review_loop_iteration: 0
context: []
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** The bold product version under README Current status can drift from the CMake SSOT (as with the stale `1.0.0-alpha.6` line), and nothing fails CI or local quality gates when that happens.

**Approach:** Keep Current status prose human-edited. Add a small sync helper that rewrites only the bold version token from CMake (`VERSION` + `MATRIX_CONTROL_PRERELEASE_SUFFIX`), a check used by pytest so drift fails CI / merge-ready, and a CONTRIBUTING release-step note to run the sync after bumping CMake.

</frozen-after-approval>

## Implementation Notes

- Added `Scripts/release/sync_readme_version.py`: sync (default) and `--check`; reuses `prepare_release.read_cmake_version` via importlib; matches first bold-backtick *semver* token under `## Current status`.
- Added `Scripts/release/tests/test_sync_readme_version.py` (tmp fixtures + live-repo guard picked up by `run_script_tests.sh`).
- Documented sync step in `CONTRIBUTING.md` Version source of truth + Recommended RC→stable flow; README already at `1.0.0-beta.1` from prior edit on this branch.
- Review patches: clarified CONTRIBUTING (pytest vs CLI `--check`), tightened token regex, added missing-token / non-semver / CLI sync tests.
- Out of scope left intentional: beta guide / `theme.typ` default strings (manuals inject CMake at compile time).

## Spec Change Log

## Review Triage Log

- Blind Hunter: CONTRIBUTING claimed CI runs CLI `--check` — **medium / patch** (reworded to pytest live guard + optional CLI).
- Blind Hunter: Recommended RC→stable flow omitted README sync — **medium / patch** (sync steps added).
- Blind Hunter: first bold-backtick token too fragile — **medium / patch** (semver-shaped regex + regression test).
- Blind Hunter: no test for Current status without version token — **medium / patch** (added).
- Blind Hunter: default CLI sync untested — **low / patch** (added idempotent CLI sync test).
- Blind Hunter: README Work in Progress badge vs public beta — **medium / defer** (product messaging; deferred-work entry).
- Blind Hunter: oneshot spec lacks AC / empty change log — **false** (oneshot template deletes AC; change log only on bad_spec loops).
- Blind Hunter: CONTRIBUTING examples omit dotted `beta.1` — **low / patch** (beta.1 examples added).
