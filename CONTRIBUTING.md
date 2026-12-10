# Contributing to Matrix-Control

Thank you for your interest in Matrix-Control! Whether you are a JUCE developer, a Matrix-1000/6/6R owner, or simply someone who appreciates clean code and vintage synthesizers, your input is welcome.

------

## Table of Contents

- [Ways to Contribute](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#ways-to-contribute)
- [Reporting Bugs](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#reporting-bugs)
- [Suggesting Features](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#suggesting-features)
- [Contributing Code](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#contributing-code)
- [Continuous Integration](#continuous-integration)
- [Releasing](#releasing)
- [Code Style Guidelines](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#code-style-guidelines)
- [Commit Message Convention](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#commit-message-convention)
- [Pull Request Process](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#pull-request-process)
- [Supporting the Project](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#supporting-the-project)

------

## Ways to Contribute

You do not need to write code to contribute. Here are several ways you can help:

- **Report a bug** — unexpected behaviour, crashes, or incorrect MIDI output
- **Suggest a feature** — something that would make Matrix-Control more useful or enjoyable
- **Improve documentation** — typos, unclear explanations, missing build instructions
- **Test on hardware** — if you own a Matrix-1000, Matrix-6, or Matrix-6R, your feedback on real-hardware behaviour is invaluable
- **Contribute code** — bug fixes, new features, performance improvements
- **Sponsor the project** — see [Supporting the Project](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#supporting-the-project)

------

## Reporting Bugs

Before opening a bug report, please check the [existing issues](https://github.com/tensquaresoftware/matrix-control/issues) to avoid duplicates.

When filing a bug, please include:

- **Your environment** — macOS version, plugin format (AU / VST3 / Standalone), DAW name and version if applicable
- **Steps to reproduce** — the minimal sequence of actions that triggers the bug
- **Expected behaviour** — what you expected to happen
- **Actual behaviour** — what actually happened
- **Logs** — if relevant, attach files from Settings → SUPPORT → OPEN LOG FOLDER (macOS: `~/Library/Application Support/Ten Square Software/Matrix-Control/Logs/`; enable DIAGNOSTIC LOGGING first if the folder is empty)
- **MIDI captures** — if the bug involves incorrect SysEx or MIDI behaviour, a MIDI Monitor capture is extremely helpful

Use the **Bug Report** issue template when available.

------

## Suggesting Features

Feature suggestions are welcome via [GitHub Issues](https://github.com/tensquaresoftware/matrix-control/issues) using the **Feature Request** template.

Please describe:

- The problem you are trying to solve, or the workflow you have in mind
- How you imagine the feature working in the context of the plugin
- Any relevant reference (e.g. behaviour of another editor, Matrix-1000 / Matrix-6 / Matrix-6R SysEx spec detail)

Note that Matrix-Control targets the **Matrix-1000** first, with **Matrix-6 / Matrix-6R** support for patch editing and device discovery. Features that exist only on the 6/6R may be considered when they fit the shared architecture.

------

## Contributing Code

By submitting a contribution, you agree that your work is licensed under the same
terms as the project ([`LICENSE`](LICENSE) — PolyForm Noncommercial 1.0.0 plus the
additional end-user grant for official binaries), and that Ten Square Software may
relicense or dual-license that contribution as part of Matrix-Control.

### Prerequisites

Please make sure you are comfortable with the project's build setup before contributing. See the [Build Instructions](https://claude.ai/chat/README.md#build-instructions) in the README.

Familiarity with the following is recommended:

- **C++17**
- **JUCE 9** framework (particularly `AudioProcessor`, `AudioProcessorValueTreeState`, MIDI I/O)
- **CMake** as a build system
- Basic knowledge of **MIDI SysEx** and the Matrix-1000 / Matrix-6 / Matrix-6R parameter model is a plus

### Getting Started

1. **Fork** the repository on GitHub

2. **Clone** your fork locally

3. Create a **feature branch** from `main`:

   ```bash
   git checkout -b feature/my-feature-name
   ```

4. Make your changes, following the [Code Style Guidelines](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#code-style-guidelines)

5. **Test** your changes (standalone mode is the fastest feedback loop; test against real hardware if possible)

6. **Commit** using the [commit convention](https://claude.ai/chat/16b5619a-506c-4e52-9a86-10a1574ec048#commit-message-convention)

7. **Push** your branch and open a **Pull Request**

------

## Continuous Integration

Every **push** to `main` and every **pull request** targeting `main` runs the [Build and Test](https://github.com/tensquaresoftware/matrix-control/actions/workflows/build-and-test.yml) workflow on GitHub Actions.

### Solo maintainer workflow (default)

Matrix-Control is primarily maintained by a **solo developer on macOS**. The default loop prioritises velocity:

1. **Local gate (before every commit):** configure and build with the macOS Debug preset, run `Matrix-Control_Tests` (see [Reproduce CI locally](#reproduce-ci-locally) below).
2. **Push directly to `main`** — no PR required for routine story work.
3. **CI runs asynchronously** on `main` (full 3-OS matrix for code changes, typically ~20–25 min; docs-only skips compile). Results are **informational** — they do not block pushes or merges.
4. **Fix cross-platform breaks** when CI reports them (batch fixes are fine between stories or before a release).
5. **Release gate (unchanged):** tag and publish only from a commit where CI is green on all three OS legs.

`main` may temporarily fail CI on Windows or Linux while macOS development continues. That is acceptable pre-release for a solo workflow; JUCE cross-platform abstractions catch most issues, but MSVC/GCC-specific compile errors still happen occasionally.

### Optional PR path

Use a PR when it helps — external contributions, large refactors, or CMake/toolchain changes you want isolated:

| Trigger | Jobs | Typical duration |
|---------|------|------------------|
| **Docs-only** — every changed path is documentation / non-build (see below), and no **`ci-full`** label on the PR | `release-script-tests` + `quality-gate` + `ci-success` (no compile) | ~1–2 min |
| **Draft PR** — code changes while draft (no `ci-full`) | `release-script-tests` + macOS Debug build/tests (Apple Silicon) | ~5–15 min |
| **Ready for review** — non-draft PR with code, `ready_for_review`, or label **`ci-full`** | `release-script-tests` + full 3-OS matrix | ~20–25 min |
| **Push to `main`** — code changes | Full 3-OS matrix | ~20–25 min |
| **Push to `main`** — docs-only | Same as docs-only row (no compile) | ~1–2 min |

**Docs-only paths** (allowlist; one non-matching file leaves this tier): `Documentation/**`, root `README*` / `CHANGELOG*` / `LICENSE*` (case-sensitive), root announcement/hero images (`*.png`, `*.jpg`, `*.jpeg`, `*.webp`, `*.gif`), `CONVENTIONS.md`, `CONTRIBUTING.md`, `_bmad/**`, `_bmad-output/**`, `.cursor/**`. Source of truth: `Scripts/ci/resolve_ci_tier.py`. An empty or unreadable path list never uses docs (fail-closed). Paths under `Source/`, `Tests/`, `Tools/`, `Scripts/`, `CMake*`, `.github/workflows/**`, etc. always use fast/full. Label **`ci-full`** is PR-only (ignored on push to `main`).

Open PRs as **draft** during active code work to use the fast tier. Mark **ready for review** or add the **`ci-full`** label when you want the full cross-platform matrix. Add **`ci-full`** on a docs PR only if you intentionally want a compile.

The aggregate job **`ci-success`** (and the three matrix leg names) are informational. They are **not** required status checks on `main`.

### Re-enable merge gate (team mode)

If the project adopts a multi-contributor workflow, restore required checks:

```bash
gh api repos/tensquaresoftware/matrix-control/branches/main/protection/required_status_checks \
  -X PATCH \
  --input - <<'EOF'
{
  "strict": true,
  "contexts": ["release-script-tests", "ci-success"]
}
EOF
```

### Matrix (full tier)

| Runner | CMake preset | Toolchain |
|--------|--------------|-----------|
| `macos-latest` (Apple Silicon) | `macos-debug-arm64` | Ninja |
| `windows-latest` | `windows-debug` | Visual Studio 2026 (x64) |
| `ubuntu-latest` | `linux-debug` | Ninja |

Each leg:

1. Checks out JUCE **9.0.6** (cached between runs)
2. Configures with `MC_BUILD_TESTS=ON` and plugin copy disabled (`USER_COPY_TO_*=OFF`)
3. Builds the `Matrix-Control` plugin target and `Matrix-Control_Tests`
4. Runs the `Matrix-Control_Tests` console binary (headless Core unit tests — no MIDI hardware)

The matrix uses `fail-fast: false` so all three OS results appear in one run. Wall time is usually driven by the Windows leg (~20–25 min typical on recent runs).

**macOS Intel:** the Build and Test full tier covers **Apple Silicon** Debug only. Official **macOS Intel (`x86_64`)** binaries are built and packed in the tag-triggered [Release](https://github.com/tensquaresoftware/matrix-control/actions/workflows/release.yml) workflow (alongside `macOS-arm64`), so GitHub Releases ship both Mac architectures.

### Reproduce CI locally

Set `JUCE_DIR` to your JUCE 9.0.6 install, then configure with the preset for your platform and the same CI flags:

**macOS (Apple Silicon):**

```bash
export JUCE_DIR=/Volumes/Guillaume/Dev/SDKs/JUCE-9
cmake --preset macos-debug-arm64 \
  -DMC_BUILD_TESTS=ON \
  -DUSER_COPY_TO_SYSTEM_FOLDERS=OFF \
  -DUSER_COPY_TO_ARTEFACTS_DIR=OFF
cmake --build --preset macos-debug-arm64 --target Matrix-Control Matrix-Control_Tests
"Builds/macOS/ARM/Debug/Matrix-Control_Tests_artefacts/Debug/Matrix-Control_Tests"
```

**Windows (PowerShell):**

```powershell
$env:JUCE_DIR = "C:\Users\Guillaume\Dev\SDKs\JUCE-9\JUCE"
cmake --preset windows-debug `
  -DMC_BUILD_TESTS=ON `
  -DUSER_COPY_TO_SYSTEM_FOLDERS=OFF `
  -DUSER_COPY_TO_ARTEFACTS_DIR=OFF
cmake --build --preset windows-debug --target Matrix-Control Matrix-Control_Tests --config Debug
& "Builds/Windows/Matrix-Control_Tests_artefacts/Debug/Matrix-Control_Tests.exe"
```

**Linux (Ubuntu/Debian):**

Install the same packages as the workflow (`build-essential`, `ninja-build`, ALSA/JACK, FreeType, X11/Mesa dev libs — see `.github/workflows/build-and-test.yml`), then:

```bash
export JUCE_DIR=/path/to/JUCE-9
cmake --preset linux-debug \
  -DMC_BUILD_TESTS=ON \
  -DUSER_COPY_TO_SYSTEM_FOLDERS=OFF \
  -DUSER_COPY_TO_ARTEFACTS_DIR=OFF
cmake --build --preset linux-debug --target Matrix-Control Matrix-Control_Tests
"Builds/Linux/Debug/Matrix-Control_Tests_artefacts/Debug/Matrix-Control_Tests"
```

**Linux file drag-and-drop (Standalone):** JUCE 9 release peers are X11 + Xdnd. On Wayland-only Ubuntu/GNOME sessions, native file-manager drags often never reach `FileDragAndDropTarget` (no PATCH NAME overlay). When Xdnd does deliver a text/`file://` payload instead of a file list, `TextDragAndDropTarget` + `DropPathParse` forward into the existing Patch/Master drop path. **Computer Patches → Open** and **Settings → LOAD** remain the guaranteed load paths. Do not treat optional AudioPluginHost smoke as a merge gate.

### GitHub Actions maintenance

Workflows target the **Node.js 24** runtime on GitHub-hosted runners. GitHub deprecated Node 20 for JavaScript actions in mid-2026; runners remove it in fall 2026. Pin first-party actions to their Node-24 majors (commit `8ac1354`, 2026-07-14):

| Action | Pinned version | Workflow(s) |
|--------|----------------|-------------|
| `actions/checkout` | `@v5` | Build and Test, Release |
| `actions/cache` | `@v5` | Build and Test, Release |
| `actions/upload-artifact` | `@v6` | Release |
| `actions/download-artifact` | `@v7` | Release |

**Upgrade policy:** When GitHub shows Node deprecation annotations, bump to the latest major of each action that declares `node24` in its `action.yml`. Prefer `@v7` over `@v8` for `download-artifact` until you explicitly need v8 behaviour (stricter digest checks, ESM migration).

**Third-party actions:** `sudara/basic-macos-keychain-action@v1` (Release macOS signing) is a **composite** action (shell only) — not affected by the Node runtime migration.

**Self-hosted runners:** Not used today. If added later, require Actions Runner **≥ 2.327.1** for Node 24 actions.

Correct-course archive: `Documentation/Devs/Plans/2026/07/2026-07-14-Correct-Course-GitHub-Actions-Node-24-Migration.md` (decision **D-047-T**).

------

## Releasing

Public downloads are published via **GitHub Releases**, triggered by pushing a semver **git tag** (not by merging to `main`).

### Version source of truth

1. Bump `project(Matrix-Control VERSION X.Y.Z)` in `CMakeLists.txt`.
2. Set `MATRIX_CONTROL_PRERELEASE_SUFFIX`:
   - **Stable release:** empty string (`""`) — required for `v1.0.0`.
   - **Pre-release:** suffix matching the tag (e.g. `beta.1` for `v1.0.0-beta.1`, `rc1` for `v1.0.0-rc1`).
3. Update `CHANGELOG.md` ([Keep a Changelog](https://keepachangelog.com/en/1.1.0/)): move the finished items from `[Unreleased]` into a new `## [X.Y.Z-suffix] - YYYY-MM-DD` section (same string as the tag without the `v`, e.g. `## [1.0.0-beta.3] - 2026-12-20`). Write tester-facing bullets (Added / Changed / Fixed / Removed), not a commit dump. Also update the `[Unreleased]` compare link at the bottom and add a `[version]` compare/release link for the new section. **This section must exist before you push the tag:** the Release workflow injects it into the GitHub Release notes under *What's New* and fails if it is missing or empty.
4. Sync the bold semver token under **Current status** in the root `README.md` (prose stays manual):

   ```bash
   python3 Scripts/release/sync_readme_version.py
   ```

   Optional dry-run: `python3 Scripts/release/sync_readme_version.py --check`.  
   CI / local script tests assert the same match via pytest (`test_repo_readme_matches_cmake_ssot`), so a drifted README fails the gate.
5. Commit CMake + README + CHANGELOG (and any other release notes), then create an **annotated tag** with a **`v` prefix** matching the version + suffix:
   - Stable: `git tag -a v1.0.0 -m "Matrix-Control 1.0.0"`
   - Beta: `git tag -a v1.0.0-beta.1 -m "Matrix-Control 1.0.0-beta.1"`
   - RC: `git tag -a v1.0.0-rc1 -m "Matrix-Control 1.0.0-rc1"`
6. Push the tag: `git push origin v1.0.0-beta.1`

The [Release](https://github.com/tensquaresoftware/matrix-control/actions/workflows/release.yml) workflow validates the tag against `CMakeLists.txt`, builds **Release** binaries on macOS / Windows / Linux, runs unit tests, packages per-OS zips, and publishes a GitHub Release. macOS ships **two** architecture ZIPs (`macOS-arm64` and `macOS-x86_64`); both must be present before `verify` / publish.

### Recommended flow (RC → stable)

1. Clear blockers (e.g. release hygiene gate — no sandbox markers in Release builds).
2. Bump version + set suffix (e.g. `rc1`), add the `CHANGELOG.md` section, run `python3 Scripts/release/sync_readme_version.py`, commit, tag `vX.Y.Z-rc1`, push tag.
3. Download assets from the GitHub Release; smoke-test on each OS (DAW + standalone).
4. For stable: set `MATRIX_CONTROL_PRERELEASE_SUFFIX=""`, add the stable `CHANGELOG.md` section, sync README again, commit, tag `vX.Y.Z`, push tag.

### Signing (intentionally unsigned / ad-hoc on macOS)

Matrix-Control is free / source-available. Release artefacts are **not** Apple-notarized and **not** Windows Authenticode-signed. No Apple Developer Program subscription and no GitHub signing secrets are required for the Release workflow.

On macOS, the Release job runs an **ad-hoc** `codesign` (`-` identity) on AU / VST3 / Standalone before packing so Gatekeeper does not report the bundles as damaged. That is not Developer ID signing and does not replace notarization.

After download, clear quarantine with `xattr -cr` on the extracted bundles. First launch may still warn that the developer is unidentified — allow via System Settings or right-click → Open.

### Local packaging (fallback)

If CI is unavailable, build Release locally and pack. Apple Silicon:

```bash
cmake --preset macos-release-arm64 \
  -DMC_BUILD_TESTS=ON \
  -DUSER_COPY_TO_SYSTEM_FOLDERS=OFF \
  -DUSER_COPY_TO_ARTEFACTS_DIR=OFF \
  -DMATRIX_CONTROL_PRERELEASE_SUFFIX=""
cmake --build --preset macos-release-arm64 --target Matrix-Control
python3 Scripts/release/prepare_release.py --tag v1.0.0 pack macos --arch arm64
```

Intel (`x86_64`) — same flags, Intel Release preset (cross-compile on Apple Silicon is fine):

```bash
cmake --preset macos-release-x86_64 \
  -DMC_BUILD_TESTS=ON \
  -DUSER_COPY_TO_SYSTEM_FOLDERS=OFF \
  -DUSER_COPY_TO_ARTEFACTS_DIR=OFF \
  -DMATRIX_CONTROL_PRERELEASE_SUFFIX=""
cmake --build --preset macos-release-x86_64 --target Matrix-Control
python3 Scripts/release/prepare_release.py --tag v1.0.0 pack macos --arch x86_64
```

A complete release needs **both** macOS archives (`…-macOS-arm64.zip` and `…-macOS-x86_64.zip`) plus Linux and Windows before `verify` / `publish-ci`.

Release + quality script unit tests (same command as CI `release-script-tests`):

```bash
python3 -m pip install -r Scripts/release/requirements-test.txt
python3 -m pip install -r Scripts/quality/requirements.txt
Scripts/quality/run_script_tests.sh
```

------

## Code Style Guidelines

Matrix-Control follows Clean Code / Clean Architecture **principles** with a **realistic, instrumented quality gate** (not extreme line counts). Details: `CONVENTIONS.md` §3.

Concretely:

- **Naming** — descriptive, intention-revealing names. Avoid cryptic abbreviations (MIDI / SysEx / AU are fine). Constants `kPascalCase`; instance members `name_`. Prefer a better name or a small extracted helper over a comment that narrates *what* the function does.
- **Functions** — one clear responsibility; stay within gate thresholds (~40 Core / ~50 GUI lines, complexity ≤10, nesting ≤4, ≤4 params in our code).
- **Comments** — prefer self-documenting code. When a comment is necessary, explain *why* (or a non-obvious constraint), not *what*.
- **SOLID** — apply where relevant (especially SRP and dependency direction GUI → Core).
- **No magic numbers** — named constants for MIDI indices and SysEx positions.
- **Formatting** — match surrounding Allman / 4-space style.
- **Before finishing a change** — compile, run relevant tests, then:

```bash
python3 -m pip install -r Scripts/quality/requirements.txt
python3 Scripts/quality/lint_touched.py
```

The script only judges **touched** C++ under `Source/` and `Tests/`. Untouched historical files are out of scope for that ticket.

When in doubt, look at existing `Source/Core` code and `CONVENTIONS.md`.

### Before pushing (optional local gate)

CI runs two early jobs on every push to `main` and on every PR: **quality-gate**
(`lint_touched.py`, ~seconds) and **release-script-tests** (pytest on
`Scripts/release/tests/` + `Scripts/quality/tests/` + `Scripts/ci/tests/`, ~1 s).
To catch **both** failures **before** `git push`, install the opt-in pre-push hook once:

```bash
python3 -m pip install -r Scripts/quality/requirements.txt
python3 -m pip install -r Scripts/release/requirements-test.txt
bash Scripts/quality/install-git-hooks.sh
```

After that, each `git push` runs the shared runner (`Scripts/quality/run_quality_gate.sh`)
on the commits you are about to send: lint on the push diff, then the same pytest
command as CI (`Scripts/quality/run_script_tests.sh`). The lint diff base matches CI
logic: remote tip for an existing branch, or `origin/main` on a first push without
upstream.

**Already had the hook installed?** Re-run the two `pip install` lines above once
(pytest / PyYAML were not required when the gate was lint-only). You do not need to
re-run `install-git-hooks.sh` unless you want the updated installer messages.

Manual check (same analyser + pytest, includes uncommitted worktree changes for lint):

```bash
python3 Scripts/quality/lint_touched.py
Scripts/quality/run_script_tests.sh
# or both via the shared runner:
Scripts/quality/run_quality_gate.sh --base origin/main
```

Temporary bypass when you accept the risk:

```bash
SKIP_QUALITY_GATE=1 git push
git push --no-verify
```

The hook does **not** run a full JUCE build or the full `Matrix-Control_Tests` suite —
only lint + script pytest. Keep compiling and running C++ unit tests as your main
pre-commit habit (see [Continuous Integration](#continuous-integration)).

------

## Commit Message Convention

Matrix-Control uses a structured commit message format inspired by [Conventional Commits](https://www.conventionalcommits.org/):

```
<type>(<scope>): <short description>
```

**Types:**

| Type       | When to use                                             |
| ---------- | ------------------------------------------------------- |
| `feat`     | A new feature                                           |
| `fix`      | A bug fix                                               |
| `refactor` | Code change that neither fixes a bug nor adds a feature |
| `docs`     | Documentation changes only                              |
| `test`     | Adding or updating tests or profiling data              |
| `chore`    | Build system, CI, dependency updates                    |
| `style`    | Formatting, whitespace — no logic change                |

**Scopes** (examples): `core`, `gui`, `midi`, `sysex`, `apvts`, `build`, `docs`

**Examples:**

```
feat(sysex): add support for Matrix-1000 single patch dump request
fix(gui): correct slider range for oscillator 2 detune parameter
refactor(core): extract SysEx validation into dedicated class
docs(readme): update Windows build instructions for JUCE 8.0.8
```

Keep the short description under 72 characters. Use the imperative mood ("add", "fix", "extract" — not "added", "fixed", "extracted").

------

## Pull Request Process

1. Ensure your branch is up to date with `main` before opening the PR
2. Fill in the PR template (description, type of change, testing notes)
3. Link any related issue(s) using `Closes #<issue-number>` in the PR description
4. Keep PRs focused — one feature or fix per PR makes review much easier
5. Be patient — this project is maintained in spare time. PRs will be reviewed as promptly as possible.

------

## Supporting the Project

Matrix-Control is developed in my free time. If you find it useful or want to help sustain its development, you can sponsor the project via [GitHub Sponsors](https://github.com/sponsors/tensquaresoftware).

Every contribution, large or small, is genuinely appreciated and helps keep the project moving forward.

------

*Guillaume DUPONT — Ten Square Software — Montpellier, France*