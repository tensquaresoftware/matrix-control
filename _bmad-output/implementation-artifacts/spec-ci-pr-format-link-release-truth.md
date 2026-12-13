---
title: 'PR CI links plugin formats; align release docs to existing tags'
type: 'chore'
created: '2026-12-13'
status: 'done'
route: 'oneshot'
review_loop_iteration: 0
context: []
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiate">

## Intent

**Problem:** PR CI builds only the shared `Matrix-Control` library plus unit tests, so AU / VST3 / Standalone link failures can slip until a tag Release. Public docs and CMake claim `1.0.0-beta.4` while the latest GitHub tag/release is `v1.0.0-beta.3`.

**Approach:** After tests (or in the same build step), link the real JUCE format targets per OS on PR CI with copy-to-system OFF. Align CHANGELOG, README Current status, CMake prerelease suffix, and PluginVersion pin tests to the last existing tag; move untagged beta.4 notes into `[Unreleased]`. Do not create tags or GitHub Releases. No GUI or MIDI behaviour changes.

</frozen-after-approval>

## Implementation Notes

- Verified 2026-12-13: `git tag` / `gh release list` → latest `v1.0.0-beta.3` only (no beta.4).
- Agent decision (from Intent “release truth” including CMake suffix): set `MATRIX_CONTROL_PRERELEASE_SUFFIX` back to `beta.3` until Guillaume explicitly tags; fold `[1.0.0-beta.4]` bullets into `[Unreleased]`; fix compare links to `v1.0.0-beta.3...HEAD`.
- PR build targets (mirror release.yml): macOS → `Matrix-Control_VST3` `_Standalone` `_AU` `_Tests`; Win/Linux → VST3 + Standalone + Tests. Drop lone `Matrix-Control` SharedCode-only target from the CI build line.
- Keep `USER_COPY_*=OFF`. No pluginval.
- Update `release.yml` comment so it no longer implies formats are Release-only; both workflows link formats because SharedCode alone is insufficient on Win/Linux.
- Extend `test_build_and_test_workflow.py` to assert format targets + `"${targets[@]}"` and reject old SharedCode-only `--target` line.
- Update CONTRIBUTING reproduce CI + local packaging fallback to format targets; bug_report placeholder; beta guide product version lines.
- Local macOS Debug link verified: Standalone, AU, VST3, Tests all linked; PluginVersion tests green at `1.0.0-beta.3`.
- No commit/push/PR/tag (Guillaume: explicit ask only; overrides generic oneshot commit).

## Review Triage Log

- Blind Hunter: beta guides still beta.4 — **high/patch**: product version lines → beta.3.
- Blind Hunter: Unreleased CHANGELOG vs guide version stamp — **low/reject** after guide patch (content claim about quirk docs unchanged).
- Blind Hunter: Releasing checklist missing guide/PluginVersion pin reminder — **defer**: process hygiene for next bump.
- Blind Hunter: Local packaging still `--target Matrix-Control` — **medium/patch**: format targets in CONTRIBUTING fallback.
- Blind Hunter: pytest misses old SharedCode-only line / `"${targets[@]}"` — **medium/patch**: asserts added.
- Blind Hunter: no release.yml format asserts in unsigned test — **false**: `test_check_release_hygiene.py` already asserts VST3/Standalone/AU.
- Blind Hunter: fragile `matrix.os` string pin — **low/reject**: intentional OS gate for AU.
- Blind Hunter: PR vs Release step name mismatch — **low/patch**: Release step renamed to match.
- Blind Hunter: README Current status mixes released vs Unreleased — **maybe-false/reject**: listed capabilities shipped in beta.3; Unreleased sentence present; no rewrite.
- Blind Hunter: spec untracked — **defer**: include when Guillaume asks to commit.
