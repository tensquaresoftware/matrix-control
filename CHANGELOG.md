# Changelog

All notable changes to **Matrix-Control** (Ten Square Software) are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project follows [Semantic Versioning](https://semver.org/spec/v2.0.0.html).
History starts at the first public beta.

`[Unreleased]` is the parking lot for product-facing changes already on `main`
that are not yet part of a tagged GitHub Release. At each release, move those
bullets into a new `## [X.Y.Z…] - YYYY-MM-DD` section (and refresh the compare
links at the bottom of this file).

## [Unreleased]

## [1.0.0] - 2026-12-24

First stable release.

### Changed

- About, the user manuals, and the release notes show 1.0.0. The manuals carry revision date 24/12/2026. This release matches the public 1.0.0-beta.5 product: patch and Master editing, Patch Mutator, Computer Patches, Bank Utility, Getting Started, HELP, six skins, and Windows Standalone ASIO.
- Release zips no longer include the beta test guides. They still include the user manuals, the factory patch names PDF, and Test-Data.

## [1.0.0-beta.5] - 2026-12-23

### Added

- Windows Standalone can use ASIO as well as the system driver (WASAPI). ASIO is a registered trademark of Steinberg Media Technologies GmbH.
- Standalone app icon (macOS / Windows / Linux).
- SETTINGS → MASTER shows the Master action result under INIT TEMPLATE: an `INFO` badge when the action succeeds, or a `WARNING` badge such as `MASTER load failed` when a Master file cannot be loaded. Click the badge cross to dismiss the result in SETTINGS and in the footer. Long MASTER results wrap in SETTINGS only, including the file name in parentheses and a long warning such as the Master read failure. The footer stays on one line. In SETTINGS, the first wrapped line lines up with the badge. SETTINGS MASTER shows only Master results, including a Master init-template failure and a rejected Master drop.

### Changed

- GETTING STARTED follows the current skin.
- Program Change follows MASTER EDIT CHANNEL: CHANNEL n uses channel n, MONO Gx uses basic channel x, and OMNI uses channel 1.
- After an action message appears, HELP stays hidden while the pointer stays still, including when a dialog closes under the pointer. HELP returns only after a real pointer move. An ERROR message still stays visible.
- SETTINGS → MASTER INIT confirmation is titled INIT ALL MASTER MODULES? and its confirm button is INIT.
- Master load failures say `MASTER load failed`. Master save failures say `MASTER save failed`.
- User manuals and beta test guides describe the footer HELP return after a pointer move and the SETTINGS MASTER action result.
- CI and source-build docs now pin JUCE 9.0.7.

### Fixed

- BANK LOCK writes the Matrix-1000 display decimal-point flag correctly.
- A click keeps keyboard focus on a slider or combo, so the computer keyboard can change the value.
- On CREAM/GREEN and CREAM/CHROMA, the keyboard-focus ring around a slider or combo is visible again.

## [1.0.0-beta.4] - 2026-12-15

### Added

- Settings → Patch Mutator → `UNSAVED MUTATIONS` (`ALWAYS WARN` / `NEVER WARN`, default `ALWAYS WARN`): `NEVER WARN` skips the `Unsaved mutations` dialog when changing patch with a non-empty mutation history and proceeds like `DISCARD`. The setting is independent of `UNSAVED STATE` and `DELETE WARNING`, and is saved with other Settings (plugin/DAW project state, or standalone prefs on next launch).

### Changed

- User manuals and beta test guides document the hardwired `FM < ENV 3` Remote Edit kick quirk (same family as LFO→DCO; kick via `AMP < VELOCITY`).
- Patch Mutator MUTATE seeds from the live patch you hear; disabled recipe modules stay frozen at live settings on MUTATE and RETRY.

## [1.0.0-beta.3] - 2026-12-10

### Changed

- PATCH EDIT parameter rows for VCF/VCA, FM/TRACK, and LFO 1/2 follow the Matrix-6/6R silk-screen order.
- Basic Patch / INIT defaults match Oberheim Basic Patch for Keyboard Mode (REASGN) and ENV 3 Sustain (20).
- User manuals and beta test guides document the Matrix-1000 hardwired LFO→DCO frequency/pulse-width quirk.

### Fixed

- Outside Unison, a stored STRIG value keeps its selection and the closed combo label uses the same skin colour as the disabled STRIG popup item (combo stays usable; value is not rewritten on load or when leaving Unison).

## [1.0.0-beta.2] - 2026-12-09

### Added

- Separate macOS downloads for Apple Silicon (`arm64`) and Intel (`x86_64`) Macs.

### Changed

- Official macOS release binaries now target macOS 11 or later.
- The user manuals and beta test guides carry a refreshed revision stamp.

### Fixed

- MIDI ports reached through an AMS cable are visible again in Settings, so the Matrix-6/6R can be selected from the port lists.

## [1.0.0-beta.1] - 2026-12-04

First public beta.

### Added

- Public beta packaging: each platform zip includes the user manuals (English and French), the beta test guides, the Oberheim Matrix-1000 factory patch names PDF, and a `Test-Data/` folder with sample patches and Masters.
- Six shipping skins: BLACK/GREEN, BLACK/CHROMA, BLACK/MINIMAL, CREAM/GREEN, CREAM/CHROMA, and CREAM/MINIMAL.
- Matrix-6/6R interrogation of the connected synth.
- Patch Mutator, Computer Patches, Bank Utility, Getting Started and in-plugin HELP.
- Linux JACK support.
- Formats: AU (macOS), VST3, and Standalone.

### Known limitations

- Windows Standalone ships without ASIO in this beta (use the system driver, WASAPI).
- macOS builds are not notarized: clear the download quarantine flag after unzipping (see the install steps on the release page).

[Unreleased]: https://github.com/tensquaresoftware/matrix-control/compare/v1.0.0...HEAD
[1.0.0]: https://github.com/tensquaresoftware/matrix-control/compare/v1.0.0-beta.5...v1.0.0
[1.0.0-beta.5]: https://github.com/tensquaresoftware/matrix-control/compare/v1.0.0-beta.4...v1.0.0-beta.5
[1.0.0-beta.4]: https://github.com/tensquaresoftware/matrix-control/compare/v1.0.0-beta.3...v1.0.0-beta.4
[1.0.0-beta.3]: https://github.com/tensquaresoftware/matrix-control/compare/v1.0.0-beta.2...v1.0.0-beta.3
[1.0.0-beta.2]: https://github.com/tensquaresoftware/matrix-control/compare/v1.0.0-beta.1...v1.0.0-beta.2
[1.0.0-beta.1]: https://github.com/tensquaresoftware/matrix-control/releases/tag/v1.0.0-beta.1
