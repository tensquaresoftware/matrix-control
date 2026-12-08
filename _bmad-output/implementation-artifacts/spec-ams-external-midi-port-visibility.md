---
title: 'AMS external MIDI port visibility + 1.0.0-beta.2'
type: 'bugfix'
created: '2026-03-08'
status: 'done'
route: 'oneshot'
review_loop_iteration: 0
context: []
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** When an AMS external device (e.g. Matrix-1000) is cabled onto an AMT8/Unitor8 port, Matrix-Control Settings hide that port because the live-ID filter only knows physical endpoint/device UniqueIDs, while JUCE exposes the external connection IDs. Product version is still `1.0.0-beta.1`.

**Approach:** Bump the product to `1.0.0-beta.2` (CMake suffix + README sync + beta guide version lines; no tag/release). Extend Apple live-ID collection so connection UniqueIDs / external objects attached to online driver endpoints match JUCE identifiers, keeping offline endpoints filtered out. Add unit tests for the matching cases.

</frozen-after-approval>

## Implementation Notes

- Version: `MATRIX_CONTROL_PRERELEASE_SUFFIX` → `beta.2`; ran `sync_readme_version.py`; updated EN/FR beta guide product version lines. No tag/release.
- MIDI: `collectLiveMidiIdSets` now calls `appendConnectedExternalIds` for each online driver endpoint — reads `kMIDIPropertyConnectionUniqueID` (endian-swapped like JUCE), adds raw connection IDs plus resolved external endpoint/entity/device UniqueIDs into existing `LiveMidiIdSets`. Offline driver endpoints still skipped; non-Apple fail-open unchanged.
- Tests: added AMS/external connection-style identifier cases in `MidiDevicePresenceMatchTests`.
- Lint: split helpers (`appendOneConnectionUniqueId`, `appendResolvedConnectionObject`) to clear CCN/NLOC gates.
- Verified: `lint_touched.py` OK; `Matrix-Control_Tests --test MidiDevicePresenceMatch` + `PluginVersion` → 0 failures.
- Review patch: pinned `PluginVersionTests` to `1.0.0-beta.2`; README status blurb + Typst `theme.typ` default version aligned.

## Review Triage Log

- README "First public beta" blurb with beta.2 — medium → patched (status prose now "Second public beta" + AMS note).
- Other version refs (CONTRIBUTING examples, pytest fixtures using beta.1 samples) — false — CONTRIBUTING uses illustrative examples; pytest fixtures are self-contained tmp trees, not product SSOT.
- Manuals Typst default `1.0.0-beta.1` — medium → patched `theme.typ` default to beta.2.
- Beta guides only version line / no AMS checklist / no changelog — defer — longer docs out of oneshot; deferred-work entry added.
- Match tests do not exercise CoreMIDI collection — defer — intentional; matching unit-tested; collection seam deferred.
- Endianness / int cast inconsistency — false — mirrors JUCE `getConnectedEndpointInfo` + existing `appendUniqueIdToken` formatting.
- Offline external still collected — false — intentional: driver-endpoint online is the gate so AMS-cabled ports stay visible (Intent).
- CFData manual release / partial length — low → rejected (simple paths today; RAII would be hygiene beyond oneshot).
- Spec incomplete for oneshot — false — route oneshot keeps Intent + Implementation Notes only by design.
- Windows/Linux not covered — false — bug is Apple CoreMIDI + JUCE connection rewrite; non-Apple already fail-open.

