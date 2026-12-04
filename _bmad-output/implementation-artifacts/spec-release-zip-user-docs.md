---
title: 'Release ZIP user docs pack'
type: 'feature'
created: '2026-12-04'
status: 'done'
route: 'dispatch'
review_loop_iteration: 1
baseline_commit: '5f70f6c47293425d15a377629f900dca9d49ef54'
context:
  - '{project-root}/_bmad-output/implementation-artifacts/11-2-cd-release-pipeline.md'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** Tag-triggered release ZIPs currently ship AU/VST3/Standalone plus README/LICENSE only. Beta testers do not get the beta test guides, user manuals, Oberheim factory patch-name PDF, or the `Test-Data/` folder the beta guides already assume is in the archive.

**Approach:** Extend `pack_platform` so every platform ZIP also includes (1) the five agreed user docs under pleasant display `arcname`s **at the ZIP root** (not under a `Documentation/` folder), and (2) the full `Documentation/Users/Beta/Test-Data/` tree as `Test-Data/...` at the ZIP root. Compile the two gitignored Typst manuals inside the existing Release `build` job before pack. Update `Scripts/release/templates` and the FR/EN beta test guides so they describe this flat layout. Keep archive filenames and binary layout unchanged.

**Decision (2026-12-04):** Keep docs at ZIP root; update beta guides to match. Do **not** ship `Support/` bug-report TXT files in the public ZIP for beta.1.

## Boundaries & Constraints

**Always:**
- Continue on branch `release/v1.0.0-beta.1` (PR #66); no new branch unless blocked.
- Identical doc + Test-Data set in all three OS ZIPs; only binaries differ.
- Rename docs at ZIP write time only (`arcname`); do not rename tracked sources for cosmetics.
- Ship `Test-Data/` under that exact folder name (guides reference it); preserve relative paths and existing filenames (including spaces).
- Fail `pack` loudly if any required doc source is missing, or if `Test-Data/` is missing/empty of expected payload.
- Preserve distinct AU / VST3 / Standalone bundle roots, hygiene check, and macOS ad-hoc codesign before pack.
- Keep workflow jobs exactly `{validate-tag, build, publish}` and tag-only trigger.
- Update `README_ZIP.template.txt` and `RELEASE_NOTES.template.md` so testers are told the ZIP contains manuals, guides, Oberheim PDF, and `Test-Data/`.
- Keep beta guide §4.1 checklists aligned with the flat ZIP layout and pleasant doc names.

**Never:**
- Do not commit the generated Typst PDF manuals (gitignore stays).
- Do not put Skin Designer, Word/Markdown manual archives, raw `*.template.*` files, Support bug-report TXT files, or an installer in the public ZIP.
- Do not notarize / Authenticode / add Intel Mac CI for this change.
- Do not push a release tag or publish a GitHub Release unless Guillaume explicitly asks.
- Do not change ZIP archive basename patterns (`Matrix-Control-v${VERSION}-*.zip`).

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Happy pack | Artefacts + five docs + Test-Data tree present | ZIP contains binaries + README + LICENSE + five docs (pleasant names) + `Test-Data/...` tree | N/A |
| Missing Typst PDF | Manual PDF not generated / missing | `pack` exits non-zero before writing a usable archive | `SystemExit` with missing path |
| Missing beta guide or Oberheim PDF | Tracked source absent | Same hard fail | `SystemExit` |
| Missing / empty Test-Data | Source tree absent or has no files | Same hard fail | `SystemExit` |
| Arcname vs source (docs) | Source `Matrix-Control-Guide-de-tests-beta.txt` | Zip entry `Matrix-Control - Guide de tests bêta.txt` | N/A |
| Test-Data paths | Source `…/Test-Data/Patches/m1kp/Pad 001.m1kp` | Zip entry `Test-Data/Patches/m1kp/Pad 001.m1kp` | N/A |
| Windows extract | Pleasant names + spaced Test-Data files | Entries extract as normal zip members (UTF-8 names) | N/A |
| Local pack without publish | `pack` only under `_local/releases/` | No GitHub Release created | Publish remains `publish-ci` only |

</frozen-after-approval>

## Code Map

- `Scripts/release/prepare_release.py` — `pack_platform` (~236–270), `_add_path_to_zip` (~219–233). Add a fixed source→`arcname` map for the five docs; recursively add `Documentation/Users/Beta/Test-Data` under zip prefix `Test-Data/`; fail if docs or Test-Data files missing. Do not change archive naming or bundle root behavior.
- `Scripts/release/tests/test_prepare_release.py` — extend pack fixtures with stub docs + a tiny `Test-Data/` tree; assert pleasant doc arcnames and at least one `Test-Data/...` entry; keep existing AU/VST3/Standalone/README/LICENSE assertions. Optionally assert Typst/compile step ordering vs pack in `test_release_workflow_structure` without changing the three-job set.
- `.github/workflows/release.yml` — in `build`, after ad-hoc codesign and before pack: install Typst (`typst-community/setup-typst` or equivalent), run `Documentation/Users/Manuals/compile-fr.sh` and `compile-en.sh` with `shell: bash`. No new jobs.
- `Documentation/Users/Manuals/compile-fr.sh` / `compile-en.sh` — reuse as-is (non-interactive; output to `PDF/Matrix-Control-Manuel-Utilisateur.pdf` / `PDF/Matrix-Control-User-Manual.pdf`).
- `Documentation/Users/Beta/Matrix-Control-Guide-de-tests-beta.txt` — source for FR guide arcname; already documents `Test-Data/` in the ZIP.
- `Documentation/Users/Beta/Matrix-Control-Beta-Test-Guide.txt` — source for EN guide arcname; same.
- `Documentation/Users/Beta/Test-Data/` — tracked patches/masters (~39 files); pack whole tree as `Test-Data/...`.
- `Documentation/Users/Manuals/PDF/Oberheim-Matrix-1000-Factory-Patch-Names.pdf` — tracked; pack with pleasant arcname.
- `.gitignore` — keep ignoring the two Typst manual PDFs (do not “fix” by committing them).
- `Scripts/release/templates/README_ZIP.template.txt` — point Getting Started / contents at in-zip manuals, guides, Oberheim PDF, and `Test-Data/`; preserve strings already asserted by tests (`ENGLISH` before `FRANÇAIS`, Christmas/Noël 2026, ASIO, etc.).
- `Scripts/release/templates/RELEASE_NOTES.template.md` — note that each ZIP includes manuals, beta guides, Oberheim patch-name PDF, and `Test-Data/`.
- `Scripts/release/templates/LICENSE_ZIP.template.txt` — leave license text alone unless a tiny cross-link is truly needed (default: no change).

**Agent decisions (user would not notice product-wise):**
- Install + compile Typst on each matrix leg (3×) inside `build` rather than a fourth job — preserves the workflow structure test and avoids artifact plumbing.
- Docs live at ZIP root next to `README.txt` / `LICENSE.txt` (flat pleasant names as specified).
- Templates folder is build-side only: update rendered content; do **not** ship `*.template.*` files inside the ZIP.
- No new `--dry-run` flag; safety remains: `pack` never publishes; only a real `v*.*.*` tag + `publish-ci` creates a GitHub Release.

**Pleasant arcnames (exact):**
- `Matrix-Control - Guide de tests bêta.txt`
- `Matrix-Control - Beta Test Guide.txt`
- `Matrix-Control - Manuel Utilisateur.pdf`
- `Matrix-Control - User Manual.pdf`
- `Oberheim Matrix-1000 - Factory Patch Names.pdf`

**Test-Data zip prefix (exact):** `Test-Data/` (mirror of `Documentation/Users/Beta/Test-Data/`)

## Tasks & Acceptance

**Execution:**
- [x] `Scripts/release/prepare_release.py` — add release-doc map + `Test-Data/` tree packing with hard fail on missing sources
- [x] `.github/workflows/release.yml` — setup Typst + compile FR/EN manuals before pack (bash on all OS)
- [x] `Scripts/release/tests/test_prepare_release.py` — assert five pleasant doc names + `Test-Data/` entries; no binary/README/LICENSE regression; keep hygiene < adhoc < pack (Typst between adhoc and pack is fine)
- [x] `Scripts/release/templates/README_ZIP.template.txt` — name manuals/guides/Oberheim PDF/`Test-Data/` among ZIP contents
- [x] `Scripts/release/templates/RELEASE_NOTES.template.md` — mention docs + Test-Data included in each platform zip
- [x] Local verification — run release unit tests; optional local `pack` with fixtures or existing local PDFs

**Acceptance Criteria:**
- Given artefacts, the five doc sources, and `Test-Data/` exist, when `pack` runs for macos/windows/linux, then each ZIP contains the prior binaries/README/LICENSE plus the five docs under the exact pleasant arcnames above plus the `Test-Data/` tree.
- Given a required doc or `Test-Data/` is missing, when `pack` runs, then it exits non-zero and does not silently ship an incomplete archive.
- Given Release CI on a tag, when the `build` job packs, then Typst manuals are compiled in-job beforehand (not relied upon from git).
- Given existing pack tests, when the suite runs, then AU/VST3/Standalone distinct roots and README/LICENSE content checks still pass.
- Given the updated templates, when README/RELEASE_NOTES are rendered, then they mention the in-ZIP docs and `Test-Data/` without dropping existing asserted phrases.
- Given no explicit publish request, when this work is developed, then no release tag is pushed and no GitHub Release is created from this session.

## Implementation Notes

- Added `RELEASE_DOCS` + `collect_release_docs()`; `pack_platform(..., project_root=)` for test stubs.
- Skips dotfiles under Test-Data (e.g. `.DS_Store`); fails if no real files remain.
- Workflow: `typst-community/setup-typst@v5` then compile-fr/en before pack (bumped from v4 after checking current major).
- Pack tests use stub project trees so gitignored manual PDFs are not required locally.
- Unrelated dirty tree files (Archives cleanup leftovers: `.gitignore`, root `README.md`, Manuals README, `fr.typ` comment) left untouched — not part of this spec.
- Verified: `pytest Scripts/release/tests/test_prepare_release.py` → 36 passed (after review patches).
- Decision 2026-12-04: keep docs at ZIP root; update FR/EN beta guides; no Support bug-report TXT in ZIP.
- Review patches: non-empty docs, required Test-Data prefixes, Typst 0.15.1 pin + `test -s`, pack unlink on failure, stronger workflow step asserts, compile OUT↔RELEASE_DOCS coupling.

## Spec Change Log

- 2026-12-04 review loop 1 — intent_gap (guides vs flat ZIP): recorded Decision keep-root + update guides; never ship Support bug TXT. KEEP: RELEASE_DOCS pleasant root arcnames, Test-Data/ prefix, Typst-before-pack in build job, stub-project pack tests.
- 2026-12-04 review loop 1 — patches: empty-doc reject, Test-Data required folders, typst-version 0.15.1, post-compile `test -s`, partial-archive unlink, workflow step-structure asserts, compile OUT coupling test.

## Review Triage Log

- Blind: doc sources checked with `is_file()` only (0-byte PDF could ship) — verdict: `medium` — real; Typst usually fails loudly but empty file still passes pack
- Blind: Test-Data only requires ≥1 file, not expected subfolders — verdict: `medium` — real vs "expected payload" wording
- Blind: compile script OUT paths not coupled to RELEASE_DOCS in tests — verdict: `medium` — verification gap
- Blind: unpinned typst-version / @v5 floating — verdict: `medium` — real CI drift risk
- Blind: fonts / 3× compile / Windows Git Bash — verdict: `maybe-false` — fonts use bundled Fonts + `--ignore-system-fonts` (font gap false); Windows path risk unverified until tag run
- Blind: Thumbs.db / nested hidden filtering shallow — verdict: `low` — reject; Test-Data is tracked; junk unlikely everyday
- Blind: beta wording ships in stable ZIP templates — verdict: `false` — this delivery is beta.1
- Blind: Windows UTF-8 extract untested — verdict: `low` — reject; zipfile UTF-8 names standard
- Blind: `_local/releases` claimed removed — verdict: `false` — still RELEASES_ROOT in prepare_release.py
- Blind: stale Code Map / hardcoded 33 / arcname duplication — verdict: `low` — reject (spec hygiene / intentional asserts)
- Edge: empty PDF — grouped with Blind empty-file — `medium`
- Edge: Thumbs.db — reject with Blind junk — `low`
- Edge: broken symlink silently dropped — verdict: `false` — tracked normal files only
- Edge: partial Test-Data subfolders — grouped with Blind #2 — `medium`
- Edge: pin typst-version — grouped with Blind #4 — `medium`
- Edge: `test -s` after compile — verdict: `medium` — cheap CI guard
- Edge: Windows compile path conversion — verdict: `maybe-false` — would be high if true; needs Windows runner
- Edge: zipfile mtime / partial archive mid-write — verdict: `medium` for truncated ZIP on exception; mtime exotic rejected `low`
- Edge: existence test counts hidden files — verdict: `low` — reject; pack already covers only-hidden
- Edge: generated set drift — grouped with OUT coupling — `medium`
- Edge claim: docs not byte-identical across OS — verdict: `low` — reject; revision-date drift acceptable for beta
- Edge claim: expected payload oversold — grouped with Blind #2
- Edge claim: workflow step order weak — grouped with verification-gap
- Verification-gap: workflow text-index only; compile OUT ≠ RELEASE_DOCS coupling — verdict: `medium` — pre-verified; disposition patch
- Verification-gap Other: guides require Documentation/ (+ bug-report files) but ZIP lays docs flat at root — verdict: `high` — frozen I/O uses root arcnames; guide §4.1 checklist will fail for testers

## Verification

**Commands:**
- `python3 -m pytest Scripts/release/tests/test_prepare_release.py -q` -- expected: all green
- Optional local pack with fixtures/stubs under `_local/releases/` -- expected: ZIP lists the five pleasant names and `Test-Data/...`; archive basename unchanged

**Manual checks (if no CLI):**
- Confirm `pack` alone cannot publish; only `publish-ci` after a real tag does.
- Document in Implementation Notes / chat: validate Release with a controlled throwaway tag only if Guillaume asks; never invent a publish dry-run that does not exist.
