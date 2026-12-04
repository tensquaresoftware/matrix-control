---
title: 'CI macOS Intel release ZIP + docs refresh'
type: 'feature'
created: '2026-12-04'
status: 'done'
route: 'dispatch'
review_loop_iteration: 0
baseline_commit: '231d67e49c9cbcf8ad99e1c500b5d014d95f01c2'
context:
  - '{project-root}/CONTRIBUTING.md'
  - '{project-root}/_bmad-output/implementation-artifacts/11-2-cd-release-pipeline.md'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** Beta guides and manuals already say macOS Apple Silicon **or Intel**, but Release CI only ships `macOS-arm64`. Intel Mac beta testers (e.g. Mathias on a late-2013 MacBook Pro) cannot run the beta.1 binaries. Project docs also under-describe fonts (README lists PT Sans Narrow only; product also uses Orbitron) and under-document the Intel release artefact.

**Approach:** Add a second macOS Release matrix leg that builds/packs `macos-release-x86_64` as `Matrix-Control-v*-macOS-x86_64.zip`, wire publish/verify/checksums for both macOS archives, upload the missing Intel ZIP (and refreshed SHA256SUMS) onto the existing `v1.0.0-beta.1` GitHub Release, and refresh the closed docs list below for Intel shipping + font truth.

## Decisions

- **beta.1 delivery:** After the CI change lands, produce the Intel ZIP (CI one-off and/or local Release) and upload it plus regenerated `SHA256SUMS.txt` onto the existing GitHub Release `v1.0.0-beta.1` via `gh release upload` / `publish-ci --clobber`. No retag. No `beta.2` for this gap alone.
- **Closed docs list:** `README.md` (fonts + platform/download wording), `CONTRIBUTING.md` (Release Intel preset / pack examples), and both beta guides under `Documentation/Users/Beta/` (explicit `macOS-arm64` vs `macOS-x86_64` download naming). Manuals (`en.typ` / `fr.typ`) out of scope unless a factual contradiction appears during edits.
- **Big Sur / OS floor:** Do **not** lower `CMAKE_OSX_DEPLOYMENT_TARGET` in this story. Ship the Intel ZIP, document the supported end-user macOS honestly where we touch docs, and treat Mathias’s Big Sur machine as possibly still out of range until he upgrades — architecture fix ≠ OS-version fix.

## Boundaries & Constraints

**Always:**
- Keep a **separate** Intel ZIP (`…-macOS-x86_64.zip`) alongside the existing arm64 ZIP — do not switch CI to a single universal binary in this change.
- Reuse preset `macos-release-x86_64` and existing `prepare_release.py pack macos --arch …` naming.
- Cross-compile Intel on GitHub `macos-latest` (Apple Silicon) via `CMAKE_OSX_ARCHITECTURES=x86_64`; run unit tests on that job (Rosetta on the runner).
- Update `verify` / checksums / publish assembly so **both** macOS ZIPs are required for a complete release.
- Deliver the Intel artefact onto existing **`v1.0.0-beta.1`** (upload + refreshed checksums; no retag).
- Docs changes stay English for repo markdown; beta guide FR stays French; keep product/UI names as in product copy.

**Never:**
- Do not add Intel to PR `build-and-test.yml` matrix in this story (Release distribution only).
- Do not enable Apple notarization / Developer ID signing.
- Do not merge arm64+x86_64 into one universal ZIP as the shipping shape.
- Do not open-ended rewrite all Documentation/; only the closed docs list in Decisions.
- Do not lower macOS deployment target / claim Big Sur support in this story.
- Do not change plugin behaviour, skins, or C++ product code except if a build/pack path forces a trivial compile flag (prefer zero C++ churn).

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Tag release with Intel CI | Push `v*.*.*` after this change | Four platform ZIPs: Linux, Windows, macOS-arm64, macOS-x86_64 + SHA256SUMS covering all | Fail publish if either macOS ZIP missing |
| Pack Intel locally | `pack macos --arch x86_64` + Intel artefacts root | Creates `…-macOS-x86_64.zip` | Existing `--force` overwrite rules |
| Re-upload to existing tag | `publish-ci` when release already exists | `gh release upload … --clobber` updates Intel ZIP + SHA256SUMS on `v1.0.0-beta.1` | Fail if assets/checksums incomplete |
| Artifact name collision | Two macOS matrix jobs | Distinct `upload-artifact` names per arch | Assemble step finds both |

</frozen-after-approval>

## Code Map

- `.github/workflows/release.yml` — Release matrix today: single macOS row `macos-release-arm64`, `archive_suffix: macOS-arm64`, `pack_extra: --arch arm64`, artefact upload name `macos-archive`. Publish job loops `linux macos windows` and expects **one** zip per platform folder — must accept two macOS zips with unique artefact names.
- `.github/workflows/build-and-test.yml` — PR CI macOS arm64 only; **out of scope** for Intel in this story.
- `CMakeUserPresets.json` — `macos-release-x86_64` → `Builds/macOS/Intel/Release` (reuse; do not invent a new preset).
- `Scripts/release/prepare_release.py` — `ReleasePaths.platform_archive(..., arch=)`, `pack`, `verify_release` required set currently defaults macOS to arm64-only via `platform_archive(platform)`; `status()` same; `publish_ci` already supports `gh release upload --clobber` when the release exists (`test_publish_ci_reuploads_when_release_exists`).
- `Scripts/release/tests/test_prepare_release.py` — asserts `macOS-arm64` in required sets / workflow text; extend for `macOS-x86_64`.
- `Scripts/release/adhoc_sign_macos_bundles.py` / `check_release_hygiene.py` — reuse as-is on Intel artefacts root.
- `README.md` — Fonts section PT Sans Narrow only; build prereqs “macOS Tahoe”; no clear end-user Intel ZIP name.
- `CONTRIBUTING.md` — documents arm64 Release pack example only.
- `Assets/Fonts/OFL.txt` — lists PT Sans Narrow, Orbitron, Montserrat, Inter, JetBrains Mono (truth for README fonts refresh).
- `Documentation/Users/Beta/*.txt` + manuals — already claim Apple Silicon or Intel; may need ZIP filename clarity only.
- Deferred note: `_bmad-output/implementation-artifacts/deferred-work.md` — prior “arm64-only in CI” decision; this story supersedes for shipping Intel as a **second** ZIP.

## Tasks & Acceptance

**Execution:**
- [x] `.github/workflows/release.yml` -- Add macOS Intel matrix row (`macos-release-x86_64`, unique artefact name, Intel artefacts_root/test_binary paths); fix publish download/assemble to collect **both** macOS ZIPs -- ship Intel distribution
- [x] `Scripts/release/prepare_release.py` -- Require both `macOS-arm64` and `macOS-x86_64` in verify/status (and any helpers that assume one macOS archive) -- release gate matches shipping set
- [x] `Scripts/release/tests/test_prepare_release.py` -- Update/extend tests for dual macOS archives + workflow expectations -- keep release script coverage green
- [x] `README.md` -- Fonts (PT Sans Narrow + Orbitron per product use / OFL.txt) + platform/download wording for dual macOS ZIPs and honest end-user macOS floor -- stop arm64-only silence / fix font truth
- [x] `CONTRIBUTING.md` -- Release Intel preset + `pack macos --arch x86_64` examples -- contributor path matches CI
- [x] `Documentation/Users/Beta/Matrix-Control-Beta-Test-Guide.txt` and `…-Guide-de-tests-beta.txt` -- Explicit `macOS-arm64` vs `macOS-x86_64` download naming -- testers pick the right ZIP
- [ ] `v1.0.0-beta.1` delivery -- Produce Intel ZIP + refresh SHA256SUMS and upload onto existing release (no retag) -- unblock Intel beta testers (**prepared; remote upload BLOCKED pending human authorization** — see Implementation Notes)

**Acceptance Criteria:**
- Given a tag-triggered Release after this change, when the workflow finishes, then GitHub Release assets include `…-macOS-arm64.zip` **and** `…-macOS-x86_64.zip` plus SHA256SUMS listing both.
- Given the existing `v1.0.0-beta.1` release, when delivery completes, then `Matrix-Control-v1.0.0-beta.1-macOS-x86_64.zip` is downloadable and SHA256SUMS lists it.
- Given README Fonts and the closed docs list, when a reader checks licenses/platforms, then Orbitron + PT Sans Narrow match `Assets/Fonts/OFL.txt`, and beta guides name both macOS ZIP suffixes.
- Given `Scripts/release/tests`, when pytest runs for prepare_release, then dual-macOS requirements pass.

## Implementation Notes

### 2026-12-04 — Dispatch implementation (remote upload blocked)

- **CI / scripts / docs landed** on branch `ci/macos-intel-release` (baseline `231d67e`). Release matrix now has four legs; publish assemble requires both macOS ZIPs; `verify`/`status` require `macOS-arm64` + `macOS-x86_64`.
- **Pytest:** `python3 -m pytest Scripts/release/tests/test_prepare_release.py -q` → 39 passed. `prepare_release.py --tag v1.0.0-beta.1 status` lists both macOS archives.
- **`v1.0.0-beta.1` remote delivery BLOCKED** by dispatch constraint (no `gh release upload` / no live `publish-ci` against the repo). Scripts and Release workflow are ready; human must authorize and run upload.

**Authorized maintainer commands (after this branch is on the commit used to build, or after a one-off Release CI run that produces the Intel ZIP):**

```bash
# Option A — local Intel Release pack (on a machine with JUCE + toolchain)
export JUCE_DIR=/Volumes/Guillaume/Dev/SDKs/JUCE-9
cmake --preset macos-release-x86_64 \
  -DMC_BUILD_TESTS=ON \
  -DUSER_COPY_TO_SYSTEM_FOLDERS=OFF \
  -DUSER_COPY_TO_ARTEFACTS_DIR=OFF \
  -DMATRIX_CONTROL_PRERELEASE_SUFFIX="beta.1"
cmake --build --preset macos-release-x86_64 \
  --target Matrix-Control_VST3 Matrix-Control_Standalone Matrix-Control_AU Matrix-Control_Tests
python3 Scripts/release/adhoc_sign_macos_bundles.py \
  --artefacts-root Builds/macOS/Intel/Release/Matrix-Control_artefacts/Release
# Compile manuals if missing from the release dir sources, then:
python3 Scripts/release/prepare_release.py --tag v1.0.0-beta.1 --force \
  pack macos --arch x86_64 \
  --artefacts-root Builds/macOS/Intel/Release/Matrix-Control_artefacts/Release

# Place/copy the other three existing beta.1 ZIPs into _local/releases/1.0.0-beta.1/
# (or download them from the current GitHub Release), then:
python3 Scripts/release/prepare_release.py --tag v1.0.0-beta.1 --force finalize
python3 Scripts/release/prepare_release.py --tag v1.0.0-beta.1 verify

# Upload onto existing release (clobber Intel ZIP + refreshed checksums; no retag):
python3 Scripts/release/prepare_release.py --tag v1.0.0-beta.1 publish-ci --yes
# Equivalent direct gh (if not using publish-ci):
# gh release upload v1.0.0-beta.1 \
#   _local/releases/1.0.0-beta.1/Matrix-Control-v1.0.0-beta.1-macOS-x86_64.zip \
#   _local/releases/1.0.0-beta.1/SHA256SUMS.txt \
#   --clobber
```

- **Surprise / risk:** No `CMAKE_OSX_DEPLOYMENT_TARGET` is set in-repo; end-user floor documented as Tahoe-class / current toolchain — Intel ZIP still will not help Big Sur without a separate deployment-target story.
- **Out of this dispatch:** no push; no live GitHub asset upload; PR `build-and-test.yml` unchanged (arm64 only).

### 2026-12-04 — Review patches

- EN beta §4.1 aligned with FR ZIP-suffix check; About This Mac tip in EN+FR §1.4; CONTRIBUTING dual-macOS sentence; Rosetta install before Intel unit tests; tautological assemble-glob assert cleaned.
- Deferred: RELEASE_NOTES.template dual-ZIP copy; CONTRIBUTING local pack vs CI targets; YAML/Python required-ZIP name duplication.
- Pytest: 39 passed after patches. Remote `v1.0.0-beta.1` Intel upload still pending human authorization.

## Spec Change Log

## Review Triage Log

- Blind Hunter — RELEASE_NOTES.template.md still single macOS block — **defer** — real visibility gap for dual ZIPs, but frozen Decisions closed docs list omitted release-notes templates; follow-up deferred-work entry.
- Blind Hunter — EN beta §4.1 lacks ZIP-suffix check that FR §4.1 gained — **medium** → **patch** — verified: EN still opens “Depending on your system…”; FR requires arm64 vs x86_64 first.
- Blind Hunter — guides omit how to tell Apple Silicon vs Intel — **low** → **patch** — one-line About This Mac tip; helps the audience that triggered the story.
- Blind Hunter — CONTRIBUTING local pack builds only `Matrix-Control`, no ad-hoc sign — **defer** — pre-existing arm64 example pattern; Intel block copied it; not introduced as a new defect shape.
- Blind Hunter — CONTRIBUTING overview “per-OS zips” / smoke “each OS” silent on two macOS arches — **low** → **patch** — one sentence; matches Decisions CONTRIBUTING refresh.
- Blind Hunter — Spec Code Map still present-tense pre-change — **false** — reject: fix would be editing this build’s spec.
- Blind Hunter — deferred-work.md bullet title still “arm64-only” — **low** rejected — cosmetic label; supersession note already present; everyday harm unlikely.
- Blind Hunter — publish assemble hardcodes same four names as Python `required_archive_names` — **defer** — pre-existing YAML/Python dual listing pattern; drift risk if a fifth asset appears.
- Blind Hunter — tautological `artifacts/*-archive/` assert (or same string) — **low** → **patch** — drop redundant or-branch.
- Blind Hunter — empty Spec Change Log / Triage while in-review — **false** — reject: meta-spec housekeeping; triage log is being filled now.
- Edge Case Hunter — x86_64 tests on arm64 runner without Rosetta install — **high** → **patch** — verified: Run unit tests step just executes the binary; Spec Always requires Rosetta tests; missing install can fail the Intel leg.
- Edge Case Hunter — Intent Approach claims beta.1 upload but diff has none — **false** — task intentionally blocked pending human remote auth; Implementation Notes document commands; not a CI wiring defect.
- Verification Gap — no gaps — noted.

## Design Notes

- Prefer **second ZIP** over universal: matches current naming, smaller per-download for Silicon users, aligns with earlier “arm64-only default” history while still offering Intel.
- Prefer **Release CI only** for Intel: PR matrix cost stays down; distribution is the user-visible gap.
- `publish-ci` already clobbers assets on an existing release — used for beta.1 Intel upload without retagging.
- Big Sur remains possibly unsupported; docs must not imply that Intel ZIP equals old-OS support.

## Verification

**Commands:**
- `python3 -m pytest Scripts/release/tests/test_prepare_release.py -q` -- expected: pass after dual-macOS updates
- `python3 Scripts/release/prepare_release.py --help` / dry status paths as useful -- expected: status lists both macOS archives when present
- Workflow review: `release.yml` matrix includes Intel row; publish assembles both macOS zips

**Manual checks (if no CLI):**
- After delivery: GitHub release `v1.0.0-beta.1` shows `Matrix-Control-v1.0.0-beta.1-macOS-x86_64.zip` and updated SHA256SUMS
- README Fonts mentions Orbitron for brand UI use + PT Sans Narrow for general UI
- Beta guides (EN + FR) name both macOS ZIP suffixes
