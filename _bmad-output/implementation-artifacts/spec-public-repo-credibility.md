---
title: 'Public repo credibility'
type: 'chore'
created: '2026-12-13'
status: 'done'
route: 'oneshot'
review_loop_iteration: 0
context: []
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** A stranger cloning or opening GitHub still sees a merge gate that can skip when an OS build failed, Claude chat links in CONTRIBUTING, a README that treats missing Dev docs as shipped, and CMake defaults that copy into Guillaume’s Dropbox.

**Approach:** Make `ci-success` run always and fail in a step unless required legs succeeded (docs-only skip of `build-and-test` remains valid). Fix CONTRIBUTING/README truth. Default artefact copy OFF with no personal paths in versioned CMake; public `CMakePresets.json`; untracked user presets / `-D` for local Dropbox copy. Add Bug/Feature issue templates and `FUNDING.yml`. Do not change plugin behaviour or GUI pixels. Do not commit, push, or open a PR in this run.

</frozen-after-approval>

## Review Triage Log

- README missing `--preset` / personal JUCE paths / VS 2022 — high-adjacent for clone story — **patch** (README now presets + placeholders + VS 2026).
- CONTRIBUTING reproduce-CI JUCE paths and missing `MATRIX_ARTEFACTS_DIR` — **patch**.
- CONTRIBUTING C++17 vs C++20 — pre-existing in a file we owned — **patch** (C++20).
- Bug template missing version — **patch**.
- `ci-success` tests too loose on docs skip — **patch** (exact skipped AND docs conjunction + cancelled()).
- CMakeLists Skin Designer “Dropbox” comment — **patch**.
- Missing PR template — **defer** (CONTRIBUTING already mentioned it; not in this scope).
- `sudara/basic-macos-keychain-action` stale in CONTRIBUTING — **defer** (untouched Release maintenance paragraph).
- `lint_touched.py` omits SkinDesigner in CONTRIBUTING prose — **defer**.
- CMake fatal errors name old `default-macos-*` presets — **defer** (pre-existing; not this gate).
- `.luthier.json` still has Dropbox copy flags — **defer** (regenerate risk; not in file list).
- `.cursorrules` still names `CMakeUserPresets.json` — **defer**.
- Example inherit set incomplete (no Intel/universal) — **low**, not expanded.
- `config.yml` blank issues without contact_links — **low**, rejected.

## Implementation Notes

- `ci-success` uses `if: ${{ always() && !cancelled() }}` (quoted via expression so YAML does not treat `!cancelled()` as a tag) and fails in the step. Docs-only: `build-and-test` skipped + `tier=docs` still exits 0.
- Public presets moved to `CMakePresets.json` with the same names CI uses. `CMakeUserPresets.json` is gitignored (`git rm --cached`); local inherit `*-artefacts` presets keep Dropbox copy on this machine. `CMakeUserPresets.json.example` uses `$env{MATRIX_ARTEFACTS_DIR}`.
- `USER_COPY_TO_ARTEFACTS_DIR` default OFF without FORCE on that cache entry; `COPY_TO_ARTEFACTS_DIR` still FORCE-synced. Empty artefacts path + copy ON is a configure FATAL_ERROR.
- `JUCE_DIR_*` maintainer fallbacks cleared; discovery remains env / `-DJUCE_DIR` / `/Applications/JUCE`.
- Tests: `Scripts/quality/run_script_tests.sh` 139 passed. `lint_touched.py` no C++. `rg claude.ai CONTRIBUTING.md` empty.
- No commit (explicit user constraint).

