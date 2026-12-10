---
title: 'Changelog Keep a Changelog and root docs hygiene'
type: 'chore'
created: '2026-12-09'
status: 'done'
route: 'dispatch'
review_loop_iteration: 0
context: []
baseline_commit: '7ccad5dde7cfcd2c0990ae185b8c03caaaa50724'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** Public betas ship on GitHub Releases, but testers have no version history of what changed, and a few root “shopfront” files still look pre-beta (empty CHANGELOG, WIP badge, no SECURITY.md).

**Approach:** Adopt Keep a Changelog as the in-repo SSOT for product deltas, inject that section into GitHub Release notes at finalize, refresh the README status badge, add a minimal SECURITY.md, and rewrite the already-published beta.1 / beta.2 Release bodies to match.

## Boundaries & Constraints

**Always:**
- English for all edited/added root and template docs (`document_output_language`).
- Keep a Changelog shape: `[Unreleased]` then dated `[1.0.0-beta.2]` / `[1.0.0-beta.1]` with Added/Changed/Fixed/Removed only when useful.
- Product-facing bullets (tester language), not commit dumps; start history at public beta (no full alpha archaeology).
- Preserve existing RELEASE_NOTES install/docs phrases required by tests (`Test-Data/`, Oberheim, manuals, beta test guides).
- SECURITY.md: short; contact `tensquaresoftware@gmail.com` (already public in beta/support guides); distinguish security vs ordinary bugs; point ordinary bugs to Issues / support guides.
- **Decision PUBLISHED_RELEASE_BODIES = YES_EDIT_NOW:** after CHANGELOG exists, `gh release edit` `v1.0.0-beta.1` and `v1.0.0-beta.2` so each body keeps Install + What’s New from that version’s CHANGELOG section.
- **Decision FUTURE_NOTES_WIRING = EXTRACT_SECTION:** `prepare_release.py` finalize injects the matching CHANGELOG section into notes (template placeholder); unit-test extract + keep zip-doc phrase asserts.

**Never:**
- Rewrite `CONVENTIONS.md` or change `LICENSE` / PolyForm terms.
- Auto-generate changelog from git log.
- Add bug bounty / SLA promises in SECURITY.md.
- Change release binary packaging, CMake version, or CI tier allowlists beyond docs already covered.

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Finalize notes happy path | CHANGELOG has `## [1.0.0-beta.2] - …` and version is beta.2 | RELEASE_NOTES.md = template with that section under What’s New | N/A |
| Missing CHANGELOG section | Version has no matching `## [version]` heading | Fail finalize with a clear error (do not publish empty What’s New) | SystemExit with path/version hint |
| Unreleased-only file | Only `## [Unreleased]` present | Same as missing section for a concrete version | SystemExit |
| Render / phrase regression | `render_template` / finalize output | Still contains Test-Data/, Oberheim, manuals, beta test guides | Fail pytest |
| Docs-only CI tier | Diff only CHANGELOG/SECURITY/README/CONTRIBUTING/templates/scripts under release if scripts change | Scripts under `Scripts/` leave docs-only tier (expect full/fast CI) — acceptable | N/A |
| Reader opens CHANGELOG | Repo root | Sees Unreleased + beta.2 + beta.1 sections | N/A |

</frozen-after-approval>

## Code Map

- `CHANGELOG.md` — empty SSOT to fill (Keep a Changelog).
- `Scripts/release/templates/RELEASE_NOTES.template.md` — GitHub body source; only `{{VERSION}}` today; add `{{CHANGELOG_SECTION}}` (or equivalent) for What’s New.
- `Scripts/release/prepare_release.py` — `render_template`, `write_release_notes`, `publish_ci` / `--notes-file`; extend to extract CHANGELOG section by display version.
- `Scripts/release/tests/test_prepare_release.py` — `test_templates_mention_zip_docs` + new extract/missing-section tests.
- `CONTRIBUTING.md` — Releasing section (~L237+); add CHANGELOG ritual before tag.
- `README.md` — badge still “Work in Progress”; Current status already `1.0.0-beta.2`.
- `LICENSE` — leave unchanged.
- `CONVENTIONS.md` — leave unchanged (rewrite out of scope).
- `Documentation/Users/Support/Matrix-Control-How-to-report-a-bug.txt` — ordinary-bug path to cross-link from SECURITY.md.
- `.github/workflows/release.yml` — finalize + publish-ci; no direct notes authoring (benefits from Python change automatically).

## Tasks & Acceptance

**Execution:**
- [x] `CHANGELOG.md` -- Write Keep a Changelog header + Unreleased + 1.0.0-beta.2 + 1.0.0-beta.1 product sections -- give testers a readable history
- [x] `Scripts/release/templates/RELEASE_NOTES.template.md` -- Add What’s New with `{{CHANGELOG_SECTION}}` placeholder before Install -- Releases page carries deltas
- [x] `Scripts/release/prepare_release.py` -- Extract matching CHANGELOG section; substitute into notes at finalize; fail clearly if missing -- future tags stay honest
- [x] `Scripts/release/tests/test_prepare_release.py` -- Cover extract happy path, missing section, and keep zip-doc phrase asserts -- CI guards the contract
- [x] `CONTRIBUTING.md` -- Document changelog bump + “section must exist before tag” in Releasing -- next release cannot forget the file
- [x] `README.md` -- Replace WIP badge with Public Beta (or equivalent) -- shopfront matches reality
- [x] `SECURITY.md` -- Add minimal vulnerability reporting policy -- GitHub Security tab has a clear path
- [x] Published releases -- `gh release edit` beta.1/beta.2 with install + What’s New from CHANGELOG -- existing Downloads page matches CHANGELOG

**Acceptance Criteria:**
- Given the repo root, when a reader opens CHANGELOG.md, then they see Unreleased plus dated beta.2 and beta.1 sections with product-facing bullets.
- Given finalize for version X, when CHANGELOG contains `## [X]`, then RELEASE_NOTES.md includes that section under What’s New and still mentions manuals / beta guides / Test-Data / Oberheim.
- Given finalize for version X, when CHANGELOG lacks `## [X]`, then finalize exits with a clear error and does not write a silent empty What’s New.
- Given CONTRIBUTING Releasing steps, when preparing a tag, then the checklist includes updating CHANGELOG before tag push.
- Given SECURITY.md, when someone looks for how to report a vulnerability, then they get email contact and guidance not to file critical issues publicly first.
- Given README badges, when viewing the top of README, then status no longer reads as generic Work in Progress for a public beta.
- Given GitHub Releases for beta.1 and beta.2, when viewing each page after edit, then Install remains and What’s New matches that version’s CHANGELOG section.

## Implementation Notes

- Local work done: CHANGELOG (dates taken from tag/release data: beta.1 2026-12-04, beta.2 2026-12-09), `{{CHANGELOG_SECTION}}` under a new "What's New" heading before Install, `extract_changelog_section()` + `write_release_notes()` wiring (extract runs before writing, so a missing/empty section leaves no notes file), CONTRIBUTING Releasing steps, README badge (Public Beta), SECURITY.md, new pytest cases.
- Extractor also drops trailing link-reference definitions (`[x]: url`) from the last section, and fails on an empty section body.
- Published releases: parent applied `gh release edit` for `v1.0.0-beta.1` and `v1.0.0-beta.2` with Install + What’s New from CHANGELOG (verified via `gh release view`).
- Verified: `python3 -m pytest Scripts/release/tests/test_prepare_release.py -q` (50 passed); earlier full Scripts run reported 133 passed.

## Spec Change Log

## Review Triage Log

- Blind/Edge/VG — CHANGELOG missing only fails at publish after full matrix; validate-tag ignores CHANGELOG — **medium** — confirmed: `validate_tag_against_cmake` checks CMake only; CI `--force finalize` is late. Route: patch (early extract in validate-tag + live pytest SSOT).
- Blind/Edge — `write_release_notes` early-return when notes exist without `--force` skips extract — **medium** — confirmed at prepare_release.py early return; CI always `--force`, local path can skip. Route: patch (extract before early return).
- Blind/Edge — CONTRIBUTING omits footer compare-link updates — **low** — real Keep a Changelog hygiene; one-sentence fix. Route: patch.
- Blind/Edge — headings-only section passes empty check — **medium** — confirmed: `section.strip()` accepts `### Added` alone. Route: patch.
- Blind — Known limitations not repeated in beta.2 — **false** — Install template still states ASIO gap; macOS unsigned note stays under Install; beta.1 documents first-beta limits intentionally.
- Blind — CRLF / YANKED / Unreleased-leak / date validation test gaps — **low** (reject) — everyday path uses LF Keep a Changelog headings; fix would add complexity without demonstrated failure.
- Blind — SECURITY.md should use GitHub private vulnerability reporting instead of email — **false** — frozen intent requires `tensquaresoftware@gmail.com`; enabling repo private reporting is separate GitHub settings work.
- Edge — `render_template` with `changelog_section=None` leaves placeholder — **low** (reject for None path) — only non-finalize callers; when section provided but placeholder missing — **medium**. Route: patch guard when section is not None.
- Edge — reference-style link defs dropped — **false** — current CHANGELOG uses inline links only; no `[text][ref]` bullets.
- Edge — duplicate `## [version]` headings take first silently — **defer** — no duplicate in repo; rare authoring mistake.
- Edge — warn when `[Unreleased]` still has bullets at tag time — **defer** — process nice-to-have; not required by frozen intent.
- Edge/Blind — “Five shipping skins” may be wrong — **medium** — `SkinVariants` lists six names including CREAM/CHROMA; README Current status also says five. Route: patch CHANGELOG (+ README Current status list).
- VG — no live test that repo CHANGELOG matches CMake display version — **medium** — confirmed vs `test_repo_readme_matches_cmake_ssot` pattern. Route: patch (same as early validate).
- VG — `match="CHANGELOG"` too broad in one test — **low** (reject) — neighbouring extract tests already distinguish missing/empty; not everyday harm.
- Edge claim — finalize AC fails when notes pre-exist without force — **medium** — same root as early-return finding; covered by that patch.

## Design Notes

**beta.2 bullets (from tag delta):** AMS-cabled MIDI ports visible again in Settings; official macOS release binaries target macOS 11+; dual macOS ZIPs (arm64 + x86_64); guides/manual revision stamp.

**beta.1 bullets (first public beta, high level):** first public beta packaging (manuals FR/EN, beta guides, Test-Data, Oberheim patch-names PDF in ZIPs); five shipping skins; Matrix-6/6R interrogation; Patch Mutator / Computer Patches / Bank Utility / Getting Started / HELP; Linux JACK; Windows Standalone without ASIO this beta; unsigned/ad-hoc macOS note already in install template.

**SECURITY.md sketch:** report via tensquaresoftware@gmail.com; do not open a public issue for exploitable issues until acknowledged; out of scope: Gatekeeper warnings, missing ASIO, MIDI/hardware quirks → use Issues or beta/support guides.

**Extract contract:** Match heading `## [{{VERSION}}]` (optional ` - YYYY-MM-DD` suffix on the same line). Body runs until the next `## [` heading or EOF. Do not include the Unreleased section for a tagged finalize.

## Verification

**Commands:**
- `python3 -m pytest Scripts/release/tests/test_prepare_release.py -q` -- expected: pass (phrase tests + new extract tests)
- Manual/`gh release view` after edit -- expected: What’s New present on beta.1 and beta.2

**Manual checks (if no CLI):**
- CHANGELOG readable; SECURITY.md coherent; README badge text; CONTRIBUTING Releasing mentions CHANGELOG; both GitHub Release pages keep Install and show What’s New.
