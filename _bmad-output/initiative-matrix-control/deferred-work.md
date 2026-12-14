# Deferred Work

## Deferred from: oneshot review of spec-ci-pr-format-link-release-truth.md (2026-12-13)

- source_spec: `_bmad-output/implementation-artifacts/spec-ci-pr-format-link-release-truth.md`
  summary: CONTRIBUTING Releasing checklist should remind to bump beta-guide product version lines and PluginVersionTests pin with CMake suffix.
  evidence: Blind Hunter; this chore fixed a suffix/docs drift but the release checklist still omits those two pins.
- source_spec: `_bmad-output/implementation-artifacts/spec-ci-pr-format-link-release-truth.md`
  summary: Commit the oneshot spec artifact with the chore branch when Guillaume asks for a commit.
  evidence: Blind Hunter; decision trail (CMake back to beta.3 until tag) lives in untracked spec until then.

## Deferred from: review of spec-ci-macos-intel-release-and-docs.md (2026-12-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-ci-macos-intel-release-and-docs.md`
  summary: GitHub Release notes template still describes a single undifferentiated macOS install block (no macOS-arm64 vs macOS-x86_64 download guidance).
  evidence: Blind Hunter; dual ZIP shipping makes the gap user-visible, but frozen Decisions closed docs list omitted RELEASE_NOTES.template.md / README_ZIP.template.txt.
- source_spec: `_bmad-output/implementation-artifacts/spec-ci-macos-intel-release-and-docs.md`
  summary: CONTRIBUTING local packaging examples still build only target Matrix-Control and omit ad-hoc codesign before pack.
  evidence: Blind Hunter; pre-existing arm64 example pattern that the new Intel block copied; CI path remains the shippable truth.
- source_spec: `_bmad-output/implementation-artifacts/spec-ci-macos-intel-release-and-docs.md`
  summary: Release publish assemble hardcodes the four required ZIP basenames also listed in prepare_release.required_archive_names().
  evidence: Blind Hunter; pre-existing YAML vs Python dual listing; drift risk if a fifth shipping asset is added.

## Deferred from: oneshot review of spec-logo-tones-flyout-full-height.md (2026-11-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-logo-tones-flyout-full-height.md`
  summary: Manual Ableton Live VST3 smoke — logo with a TONES look active, open Skin > TONES, confirm menu stays open and all fifteen tones are reachable.
  evidence: Blind Hunter; prior height cap was a blunt Ableton guard; main-only Y clamp retained; needs DAW confirmation, not a code patch.
- source_spec: `_bmad-output/implementation-artifacts/spec-logo-tones-flyout-full-height.md`
  summary: Short editors with free space above the menu still clip below instead of growing upward.
  evidence: Blind Hunter; upward grow would move main-panel Y and fight the Ableton clamp; wheel scroll remains fallback when parent clips.
- source_spec: `_bmad-output/implementation-artifacts/spec-logo-tones-flyout-full-height.md`
  summary: No scroll cue or keyboard fallback when the parent still clips a tall TONES flyout.
  evidence: Blind Hunter; Intent keeps wheel-only as clipped fallback; scrollbar/cue is a separate UX polish.
- source_spec: `_bmad-output/implementation-artifacts/spec-logo-tones-flyout-full-height.md`
  summary: No automated layout tests for expandedH / maxH / fittedFlyoutH (tall with room, tall clipped, short family).
  evidence: Blind Hunter; logo mount/clamp tests already deferred in spec-logo-popup-vst3.md.

## Deferred from: oneshot review of spec-contextual-help-control-names.md (2026-11-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-contextual-help-control-names.md`
  summary: No automated assertion that every control HELP string embeds its face label (beyond golden Mutator / Wave 2 samples).
  evidence: Blind Hunter; ship risk covered by existing copy-pin tests; exhaustive generator test is follow-up.
- source_spec: `_bmad-output/implementation-artifacts/spec-contextual-help-control-names.md`
  summary: `inventory-contextual-help-messages.md` still lists pre-label HELP copy.
  evidence: Blind Hunter; PluginDisplayNames.h is production SSOT; inventory refresh is docs hygiene.

## Deferred from: code review of spec-unify-logs-application-support.md (2026-11-19)

- source_spec: `_bmad-output/implementation-artifacts/spec-unify-logs-application-support.md`
  summary: `enableFileLoggingForSession` / `enableApvtsLogging` still name “file” logging while they are console-only after SUPPORT_ONLY_FILES.
  evidence: Blind Hunter; rename is broader API polish; Internal console helpers + comments mitigate everyday confusion.
- source_spec: `_bmad-output/implementation-artifacts/spec-unify-logs-application-support.md`
  summary: Done sibling `spec-diagnostic-logging-support.md` still documents Debug repo `Logs/` and dual-path acceptance text superseded by this unify work.
  evidence: Blind Hunter; historical done artifact; unify spec is the new SSOT for destinations.
- source_spec: `_bmad-output/implementation-artifacts/spec-unify-logs-application-support.md`
  summary: CONTRIBUTING documents only the macOS Application Support path for attaching logs; Windows/Linux equivalents missing.
  evidence: Blind Hunter; OPEN LOG FOLDER remains primary; multi-OS path list is docs polish.
- source_spec: `_bmad-output/implementation-artifacts/spec-unify-logs-application-support.md`
  summary: `PluginProcessorInternal.h` includes full MidiLogger/ApvtsLogger headers for two inline console helpers.
  evidence: Blind Hunter; coupling acceptable for small helpers; .cpp home only if include cost hurts.
- source_spec: `_bmad-output/implementation-artifacts/spec-unify-logs-application-support.md`
  summary: No automated long-SysEx assertion for wrap-at-120 multi-line readability after hex pre-wrap removal.
  evidence: Blind Hunter; short one-line was the smoke ask; long-dump layout is follow-up.

## Deferred from: code review of spec-diagnostic-logging-support.md (2026-11-19)

- source_spec: `_bmad-output/implementation-artifacts/spec-diagnostic-logging-support.md`
  summary: Multi-instance singleton Midi/Apvts loggers plus process-wide LogSessionHeader snapshot/instance fields can cross-talk; one instance teardown can close files while another still has diagnostic ON.
  evidence: Blind + Edge; pre-existing singleton design; header statics amplify the same v1 defer (refcount out of scope).
- source_spec: `_bmad-output/implementation-artifacts/spec-diagnostic-logging-support.md`
  summary: No end-to-end automated proof of PluginProcessor diagnostic on/off and Debug-lab coexistence while diagnostic owns file sinks.
  evidence: Verification Gap + Acceptance; processor not linked in Matrix-Control_Tests; already recorded in prior triage.
- source_spec: `_bmad-output/implementation-artifacts/spec-diagnostic-logging-support.md`
  summary: With diagnostic ON, MidiLogger file I/O can still run from MIDI/SysEx threads (not message-thread-only).
  evidence: Acceptance Auditor; pre-existing call sites; not introduced by SUPPORT toggle alone.
- source_spec: `_bmad-output/implementation-artifacts/spec-diagnostic-logging-support.md`
  summary: Stale cached MATRIX_BUILD_*=ON can FORCE MC_BUILD_* ON even when configuring with explicit MC_BUILD_*=OFF.
  evidence: Blind Hunter; aliases intentionally one-way ON for legacy scripts.
- source_spec: `_bmad-output/implementation-artifacts/spec-diagnostic-logging-support.md`
  summary: `.cursorrules` still documents MATRIX_BUILD_TESTS while CI/CONTRIBUTING use MC_BUILD_*.
  evidence: Blind Hunter; agent-context file outside this feature patch.

## Deferred from: code review of spec-skin-editor-mappings-ergonomics.md (2026-11-03)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-ergonomics.md`
  summary: After column filters reshape `objects_`, `focusedObject_` may still be in range but point at a different object table (outline highlights the wrong group). Build B only clamps when the index is out of range.
  evidence: Edge Case Hunter; `rebuildRows` clears focus only when `focusedObject_ >= objects_.size()`; rebind-by-object-name would settle it.

## Deferred from: review of spec-skin-editor-mappings-ergonomics.md (2026-11-03)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-ergonomics.md`
  summary: No automated panel harness that left-click on a Mappings header sorts and right-click opens the filter menu (helper-only `headerGestureForClick` tests stay green if mouseUp wiring regresses).
  evidence: Verification Gap; Matrix-Control_Tests does not drive SkinEditorMappingsPanel mouse handlers; manual header smoke remains the gate. (Reconfirmed in Build B + polish code review.)

## Deferred from: review of spec-skin-editor-product-combo-first-skin.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-product-combo-first-skin.md`
  summary: No automated pin that Skin Editor `loadSessionOrBaseline` calls `forceProductToFirstAvailable` after session load (helper tests alone stay green if the call is removed).
  evidence: Verification Gap + Blind Hunter load-fail/wiring gap; Matrix-Control_Tests does not link Skin Editor MainComponent; manual Cream→quit→relaunch smoke remains the gate.

## Deferred from: oneshot review of spec-skin-editor-mappings-global-filter-reset.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-global-filter-reset.md`
  summary: No automated coverage for Mappings global clear-all filter badge (visibility, right-edge layout, mouse-up clears all four filters).
  evidence: Blind Hunter; paint-only action-row hit target, same class of GUI chrome that prior Mappings filter stories left to manual smoke.

## Deferred from: oneshot review of spec-skin-editor-mappings-filter-scroll-preserve.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-filter-scroll-preserve.md`
  summary: When column filters add or remove whole object groups above the watched table, absolute view-Y restore can still leave that table off-screen (or leave focus chrome scrolled away).
  evidence: Blind Hunter; frozen oneshot Approach mirrors Palette absolute Y and forbids re-pinning to Object on filter; prove with Object-at-top then filter that collapses tables above, then consider anchoring delta to focused object sectionY when it remains in the filtered set.

## Deferred from: code review of spec-skin-chrome-decorrelation.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-chrome-decorrelation.md`
  summary: Skin Editor Mappings focus-pad paint / rowIndexAtY / layoutContent alignment with rebuildRows is not unit-tested; pad fix relies on manual smoke.
  evidence: Verification Gap; no Mappings panel harness in Tests/; one-pixel pad coherence is real but not worth a new panel fixture in this chrome rename.

## Deferred from: review of spec-skin-chrome-decorrelation.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-chrome-decorrelation.md`
  summary: No unit pin that PluginEditor/MainComponent paint fillAll reads WindowSurface Background (seed distinctness alone stays green if fill reverts to HeaderPanel).
  evidence: Verification-gap + Blind Hunter; repo does not unit-test editor paint paths; manual layout-gap smoke remains.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-chrome-decorrelation.md`
  summary: No unit pin that Settings/About close buttons read Dialog Glyph (seed Glyph assert alone stays green if crossColour points elsewhere).
  evidence: Verification-gap; close-button paint not covered by unit suite; manual Settings/About smoke remains.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-chrome-decorrelation.md`
  summary: Import last-wins if a Dev JSON carries both legacy WindowClose/DarkPanel and new Dialog/ChromeText rows for the same key after remap.
  evidence: Edge Case Hunter maybe-false; pre-existing mappings[key]= assignment; settle by crafting dual-row JSON fixture if authors hit it.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-chrome-decorrelation.md`
  summary: Historical `_bmad-output` / agent notes may still name DarkPanel or WindowClose and mislead later work.
  evidence: Blind Hunter; docs/agent-context outside this chrome rename blast radius.

## Deferred from: code review of spec-skin-colourset-model-and-editor.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-colourset-model-and-editor.md`
  summary: GPC 3 must wire PeakIndicator and Led ColourSets independently; Dev skins that remapped Led no longer tint Peak after the object split.
  evidence: Edge Case Hunter; intentional Led/Peak separation; product zone→set wiring is the next wave.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-colourset-model-and-editor.md`
  summary: Seeded k1…k4 still share identical Black/Cream hues; Unbound/export only becomes painful once authors diverge sets for Duo.
  evidence: Fresh ColourSet review; intentional mono seed until Duo wiring / distinct hues.

## Deferred from: code review of spec-linux-jack-device-apply.md (2026-10-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-linux-jack-device-apply.md`
  summary: Unit-test that `tryApplySetupWithBufferFallback` wires `getCurrentAudioDeviceType()` through `requestedSampleRateForBufferFallbackSuccess` (helper bypass would still leave current unit expects green).
  evidence: Blind Hunter; needs AudioDeviceManager fake or equivalent; residual after helper extraction.
- source_spec: `_bmad-output/implementation-artifacts/spec-linux-jack-device-apply.md`
  summary: Revisit preferred-setup / profile overlay after a JACK open so a listed preferred rate cannot drive a pointless second apply against the server clock.
  evidence: Blind Hunter; pre-existing `syncPreferredSetupFromDeviceManager` path; out of this rate-gate fix.

## Deferred from: review of spec-linux-jack-device-apply.md (2026-10-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-linux-jack-device-apply.md`
  summary: Unit-test the empty buffer try-order fallback (including bufferSize <= 0) without a live audio device.
  evidence: Blind Hunter; current apply path needs AudioDeviceManager or a new pure helper beyond this JACK rate-gate fix.
- source_spec: `_bmad-output/implementation-artifacts/spec-linux-jack-device-apply.md`
  summary: Move server-clock / JACK rate-enforce policy next to Core `didBufferFallbackTrySucceed` if a second server-clock backend appears.
  evidence: Blind Hunter; detection helpers live in AudioDeviceSetupSync today (same pattern as ASIO); YAGNI until another driver needs it.

## Deferred from: review of spec-linux-jack-audio.md (2026-10-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-linux-jack-audio.md`
  summary: Confirm on a Linux machine or green CI that Standalone Settings → AUDIO → DRIVER TYPE lists JACK when JACK/PipeWire-JACK client libs are available.
  evidence: Change was implemented and off-path tested on Windows; Linux compile needs jack headers (CI already installs libjack-jackd2-dev) but live DRIVER TYPE smoke was not run in this session.
- source_spec: `_bmad-output/implementation-artifacts/spec-linux-jack-audio.md`
  summary: Optional LGPL / libjack third-party notice for documentation or release hygiene when shipping Linux Standalone with JACK enabled.
  evidence: JACK client is LGPL with dynamic libjack load (JUCE model); Intent deferred manual notice for this chantier.

## Deferred from: review of spec-gh-42-windows-standalone-asio.md (2026-10-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-gh-42-windows-standalone-asio.md`
  summary: Before the first public GitHub/release binary that includes ASIO, add Steinberg ASIO SDK attribution / third-party notice (LICENSE or release hygiene) per ASIO Usage Guidelines.
  evidence: Enabling `JUCE_ASIO` creates a Steinberg dependency; this story deferred docs/manual and kept a human publish gate until countersignature.

## Deferred from: Windows alpha.3 Live 12 smoke (2026-10-28)

- source_spec: none (user-manual follow-up)
  summary: Document Ableton Live (Windows) **Auto-Scale Plugin Window** in `Documentation/Users/manuel-utilisateur.md` — default ON bitmap-scales the VST3 UI and looks blurry at every Matrix-Control UI Scale; Standalone stays sharp. Ableton’s own guidance: for freely scalable VST3 UIs, disable Auto-Scale (Browser → right-click plug-in icon), then reload the device. Natural homes: Ableton Live subsection under master-keyboard / plugin routing, and/or §15 Apparence / UI Scale, and/or §16 Standalone vs plugin. Confirmed on Lenovo Windows + Live 12 with alpha.3 CI builds.
  evidence: Owner smoke 2026-10-28; Ableton help “Recommended Graphics Settings (Windows)” Auto-Scale exception for freely scalable VST3.

## Deferred from: code review of spec-device-setup-assistant.md (2026-09-18)

- **Editor-ready open wiring only covered by pure bool helper** — `shouldOpenDeviceSetupAssistant` is unit-tested; UiConstruction `promptDone` → open path is not. Deferred: repo unit tests stay on Core/pure helpers; PluginEditor construction harness is out of this chantier's test style.
- **Packed Inquiry version normalize duplicated** — `EpromTypePolicy::normalizeVersionToken` and `TSS::formatDeviceVersionForDisplay` share the same “120” → “1.20” rule. Deferred: Shared extraction is more than a direct patch; current copies match.

## Deferred from: review of spec-device-setup-assistant.md (2026-09-18)

- source_spec: `_bmad-output/implementation-artifacts/spec-device-setup-assistant.md`
  summary: DEVICE SETUP port readiness uses non-empty combo selection, not a confirmed open/usable MIDI port; Inquiry already refuses closed ports.
  evidence: Dialog mirrors header selection model; tightening readiness would need a shared open-port SSOT beyond this assistant chantier.

## Deferred from: review of spec-settings-device-eprom-type.md (2026-09-18)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-device-eprom-type.md`
  summary: Former NORDCORE-optimised SysEx delay substring detection was removed; Nordcore firmwares now follow UNKNOWN/FACTORY stock delay with no Settings item.
  evidence: Intentional EPROM taxonomy excludes Nordcore; document migration for rare owners if needed later.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-device-eprom-type.md`
  summary: No automated test that Device Inquiry success sets kEpromTypePromptPending without writing EPROM TYPE.
  evidence: Would need MidiManager inquiry success harness (similar to Master pull-on-connect); manual first-connect checks cover this chantier.

## Deferred from: Settings DEVICE / EPROM TYPE scope split (2026-09-18)

- source_spec: none
  summary: ~~Add INTERFACE Settings section (first) with CONTEXTUAL HELP SHOW/HIDE for furtive footer help.~~ **Resolved 2026-09-27**: `spec-settings-interface-contextual-help.md`.
  evidence: Independently shippable GUI preference; deferred so DEVICE + EPROM TYPE can land alone.
- source_spec: none
  summary: If Settings content outgrows a compact non-scrolling modal, consider Ableton-style vertical tabs instead of a general scroll.
  evidence: Agreed fallback only if compact layout is insufficient later.

<!-- Consumed 2026-09-18: Unison Detune (CC 94) gated on Settings EPROM TYPE — see spec-unison-detune-cc94.md -->

## Deferred from: code review of spec-unison-detune-cc94.md (2026-09-18)

- **MiscPanel EPROM graying / restore refresh has no automated GUI check** — `refreshUnisonDetuneGraying` is Core-adjacent UI wiring; unit suite stays on policy/MIDI/mapper. Deferred: grayed-click footer already manual in Verification; panel enablement follows project GUI convention.
- **Sticky-footer inventory missing `kUnisonDetuneOptimisedEpromFooter`** — New INFO string not listed in `inventory-sticky-footer-messages.md`. Deferred: sticky-footer inventory pass is out of scope (same pattern as `kMasterPullFailed`).
- **MiscPanel hardcoded Detune cell index** — `kUnisonDetuneCellIndex = 4` matches other ModulePanel grayed-cell patterns; layout mirror locks order. Deferred: id-based lookup would need a `BaseModulePanel` API beyond this chantier.

## Deferred from: code review of spec-master-pull-on-connect.md (2026-09-18)

- **Sticky-footer inventory missing `kMasterPullFailed`** — New Master pull-on-connect failure string is not listed in `inventory-sticky-footer-messages.md` / Settings footer table. Deferred: sticky-footer inventory pass is out of scope for this chantier (separate dirty inventory artifact).

## Deferred from: spec-gui-wide-footer-contextual-help.md (2026-09-16)

- **Project-popup defer unit coverage** — `shouldDeferContextualHelpClearForProjectPopup` / `HeaderLogoPopupMenu` type recognition not unit-tested (only Mutator bool helper).
- **Rename `shouldDeferContextualHelpClearForMutatorPopup`** — public helper name is Mutator-era; call sites now mean any project popup.
- **Shared FocusChangeListener / binder consolidation** — each panel binder registers a global focus listener; optional single dispatcher later.
- **`setHostShowingPredicate` beyond Mutator** — other hideable tabs do not gate HELP on visibility.
- **Optional HELP targets not in frozen Desktop inventory** — Bank Utility module header; Ramp/Portamento Master Override badge; Settings non-shortcut row labels.
- **`bindParameterCellHelps` length assert** — silent skip if cell count drifts from help array.
- **MatrixModulation / Mutator comment hygiene** — leftover include / duplicate ContextualHelp block comment.

## Deferred from: code review of spec-gui-wide-footer-contextual-help.md (2026-09-16)

- **Project-popup defer unit coverage** — reconfirmed; still only Mutator bool helper in tests.
- **Rename Mutator-era popup defer helper** — reconfirmed.
- **Shared FocusChangeListener / multi-binder consolidation** — reconfirmed; out of scope for this review pass.
- **`setHostShowingPredicate` on hideable Patch Manager tabs** — reconfirmed (Settings/About tracked separately as patch in Review Findings).
- **Optional HELP targets outside Desktop inventory** — reconfirmed.
- **`bindParameterCellHelps` length assert** — reconfirmed.
- **Mutator ContextualHelp duplicate banner comment** — reconfirmed.

## Deferred from: spec-unison-matrix-1000.md (2026-09-11)

- **Global GUI↔SysEx combo encoding audit** — Keyboard Mode choice order was fixed for param 48; a full audit of all GUI combo indices vs packed SysEx encodings remains out of scope for this delivery.

## Deferred from: code review of spec-computer-patches-save-as-naming.md (2026-09-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-save-as-naming.md`
  summary: SAVE AS picker may skip a second overwrite confirm when the final uppercase sibling differs from the path the native dialog already confirmed.
  evidence: dialog warns on chosen path; code returns siblingFile(normalized) which can be a different case-sensitive path.

<!-- Resolved 2026-09-04: case-fold twin `.syx` removal via removeCaseFoldTwinSyxFiles after successful SAVE. -->

## Deferred from: Settings modal reorg (2026-09-03)

- **Release diagnostic logging toggle** — Settings no longer shows a LOGGING row (hidden until designed). Revisit later: optional user-facing Support/Diagnostic log (single on/off for MIDI + APVTS + future loggers), file location, size/rotation limits, and release performance cost before exposing in the Settings modal.
- **Ask-once / footer vocabulary vs Settings** — Settings now says SYSEX / FILE NAMES; the ask-once dialog and Computer Patches load footer still say “Internal name” / “Filename”. Align product copy in a follow-up.
- **Core policy header filenames** — `UnsavedEditWarningPolicy.h`, `MutatorDeleteWarningPolicy.h`, `PatchNameDisplayMode.h` still use older names while Settings IDs speak Unsaved State / Delete Warning / Matrix-1000 Patches Names. Rename files/namespaces when convenient.
- **Unused Settings display strings** — ~~SKIN / UI SCALE (and related) remain in `PluginDisplayNames::Settings` but are not shown in the reorganized modal; cleanup with the next Settings surface pass.~~ **Superseded 2026-10-08 (Correct Course GETTING STARTED):** Epic GS-1 surfaces UI SCALE + SKIN (and Getting Started block) under Settings → User Interface; string cleanup rides that chantier — do not treat as a separate open deferral.
- **Settings GUI regression tests** — no automated coverage for section order, combo labels/IDs, or design width/height.

## Deferred from: code review of spec-settings-modal-sections-and-naming.md (2026-09-03)

- **Fixed Settings height vs plugin/standalone** — `kDesignHeight = 420` does not shrink when HARDWARE LATENCY is hidden in standalone; empty vertical space remains. Pre-existing layout debt; revisit with a content-driven height pass.

## Deferred from: code review of spec-patch-mutator-playable-calibration.md (2026-08-29)

- **Incomplete calibration / anti-silence tests** — motion guarantee, Preserve destination invent, choice-step limits, Consonant/Dissonant set membership, active-DCO cardinality, escalated ENV floors and FM nudge are only partly covered; re-open in the tests review chunk.
- **Kindred LFO “rates that breathe”** — addendum A4 #4 is SHOULD; Kindred soft-avoid of very-slow + deep toward volume not implemented in this Must ship.
- **Unused `amplitudeDestinations` catalog** — built in `MatrixModChoiceCatalog` but never read; cleanup after Must patches land.
- **Engine boundary tests** — APVTS MODE/PITCH/octaves → recipe, forced RETRY diversity re-roll, and no-change footer copy lack direct assertions; cover in tests chunk.
- **Legacy Amount/Random surface** — descriptors and session defaults still present for migration; not primary UI; cleanup follow-on.
- **MODE-aware RETRY diversity threshold** — fixed 3-byte bar for all MODEs; Kindred may hit fallback often (A4 #5 SHOULD).
- **Pitch UI helper / recipe-property / Compare-lock tests** — pure id helpers and property list untested; cover in tests chunk.
- **MODE/PITCH component ids** — hand-built combos lack WidgetFactory SSOT ids; harness tooling follow-on.
- **Compare inactive paint on HierarchicalComboBox** — Compare lock uses setEnabled only (same as History); optional setInactiveAppearance polish.
- **Remaining calibration test gaps (after chunk 4 triage)** — Consonant/Dissonant set membership + octave window; choice-step / WaveSelect CHOIX / active-DCO cardinality; escalated ENV + FM nudge; filter/Mix through full apply; engine buildRecipeFromApvts A/R + octaves; pitch UI id helpers / compact labels; soft probabilistic gates; Preserve empty-timbre invent.

## Deferred from: smoke playable calibration (2026-08-29)

- None outstanding from silence cases 1–7 (ENV 2 sustain/release; MM amplitude openers; FREQ&lt;ENV1 negative depth; near-zero resonance + MM→VCF freq; velocity soft-kill + LFO→VCA tremolo cap; Banjo-style filter openers + ENV 1 amp; ENV 2 external trigger / DADR / long delay → keyboard volume path). UI: PRESERVE→KEEP shipped; ± glyph OK on PT Sans Narrow; KINDRED at width limit (monitor only).
- **PITCH Consonant/Dissonant contract** — relative DCO1↔DCO2 intervals + MODE repick ladder shipped; PITCH combo greys when no DCO is both mutable and audible (or Compare on). Optional: joint transpose under Warp/Wild.
- **MutationMatrixModPolicy.cpp over light file-size gate** — useful lines ~430 after Cas 5–6 openers; split helpers on next MM policy touch.

## Deferred from: code review of commit d8e20d0 — editorial undo MIDI resync + stack depth (2026-08-26)

- **Tests sur le vrai `PluginProcessor`** — la politique MIDI editorial (quiet window, coalesce cancel, ordre resync/flush) est vérifiée via `EditorialUndoMidiHarness` dupliqué, pas via `PluginProcessor::performEditorialUndo()` ; une régression production pourrait repasser inaperçue malgré le smoke MIDI Monitor validé manuellement.
- **Limites undo production non épinglées** — `fullApvtsLayoutWithProductionUndoLimitsAllowsThreeSequentialUndos` injecte `(100, 100)` dans le harness ; un revert de la ligne `PluginProcessor.cpp` ne ferait pas échouer les tests.
- **Params master absents des tests MIDI editorial** — `EditorialUndoMidiHarness` n’exerce pas `suppressMasterParameterSysEx_` ni `apvtsMasterMapper` dans le resync ; branche master non couverte par les nouveaux tests.
- **Doc `undo-policy.md` incomplète** — pas de scénarios MIDI dans la edge matrix ; pas de doc du couplage `setMaxNumberOfStoredUnits(max, minTransactionsToKeep)` ; pas de note sur le blocage granular SysEx pendant la fenêtre quiet ~500 ms après undo/redo.
- **Test d’éviction à 101 transactions** — contrainte SPEC « 100 transactions avec éviction du plus ancien » non vérifiée par ce commit (hors périmètre du bugfix 3-undo).

## Deferred from: code review of spec-undo-redo-patch-editing epic transversal (2026-08-24)

- Master-parameter editorial undo/redo has no `UndoManager*` test coverage (CAP-1 master scope).
- Matrix Mod module Init/Paste `beginEditorialTransaction` paths untested (patch-module bulk tests only).
- Patch load checkpoints (device dump, computer `.syx`, Internal Patches navigation) not asserted end-to-end via `PatchManagerActionHandler` — `UndoManagerCheckpointPolicyTests` seam test manually clears stack instead of calling `establishEditorialCheckpoint()`.
- Slider/display widget undo tests simulate harness writes or run keys without stack assertions — production `TSS::Slider` / display binding paths not regression-protected.
- Undo-policy edge rows untested: two edits + one undo → still dirty; mutate → tweak → undo reverts tweak only; display redo SysEx resync; compare-active blocks redo (undo-only test today).
- Envelope display grouping: multi-parameter drag session tests only `kAttack` within one undo step.
- `PluginProcessor::swapMatrixModBusContents` reorder undo covered only via local `UndoReorderHarness`, not processor integration.

## Deferred from: code review of spec-12-4-matrix-mod-reorder-undo-and-keyboard-shortcuts (2026-08-24)

- No automated `PluginEditor::keyPressed` undo/redo test — AC4 is covered by manual verification in spec; GUI harness cost deferred for v1.
- Envelope/TrackGenerator binding `getUndoManager()` → `apvts_.undoManager` — minor supporting fix outside listed tasks.
- Manual §7 omits undo-policy extras (checkpoint clears, stack depth, dirty state) — AC6 satisfied; fuller manual alignment deferred to story 12-5 stack-clear work.

## Deferred from: code review of spec-12-3-interactive-display-gesture-transactions (2026-08-24)

- I/O matrix “external sync during drag” row not covered — no test asserts listener-only refresh of a non-active parameter leaves undo stack unchanged during an open gesture.

## Deferred from: code review of spec-12-2-bulk-editorial-transactions-for-init-and-paste-module (2026-08-24)

- PluginProcessorConstruction `beginEditorialTransaction` hook wiring has no dedicated test; `UndoManagerModuleBulkTests` harness duplicates the lambda.
- Init redo not covered in bulk undo tests (paste redo is covered).
- Temp init fixture directories created in bulk tests are not deleted after runs.
- Duplicate `valueTreePropertyChanged` logic between `PasteUndoHarness` and `InitUndoHarness`.

## Deferred from: quick-dev spec-clipboard-compatible-blink-feedback (2026-07-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-clipboard-compatible-blink-feedback.md`
  summary: No PluginProcessor integration tests for arm/disarm, Escape clear, or cross-patch unlock via onPatchLoaded.
  evidence: Blind Hunter; resolver unit tests cover blink roles; processor lifecycle verified manually / by wiring.

- source_spec: `_bmad-output/implementation-artifacts/spec-clipboard-compatible-blink-feedback.md`
  summary: Escape may not reach PluginEditor when a child component keeps keyboard focus (text fields / host focus policy).
  evidence: Edge Case Hunter; mitigated by grabKeyboardFocus on mouse down; JucePlugin_EditorRequiresKeyboardFocus is still 0 for hosts.

- source_spec: `_bmad-output/implementation-artifacts/spec-clipboard-compatible-blink-feedback.md`
  summary: Compare lock parent alpha can fight per-button blink alpha on C/P during Compare.
  evidence: Blind Hunter; Compare and clipboard feedback are rare simultaneous; revisit only if UX conflict appears.

## Deferred from: quick-dev spec-clipboard-lfo-skip-incompatible-mods (2026-07-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-clipboard-lfo-skip-incompatible-mods.md`
  summary: No footer / UX cue when LFO (or DCO) cross-paste intentionally leaves module-specific params unchanged.
  evidence: Blind Hunter; D-060 already specifies implicit UX — user manual EN/FR still to mention skip-vs-map for LFO mods.

- source_spec: `_bmad-output/implementation-artifacts/spec-clipboard-lfo-skip-incompatible-mods.md`
  summary: Cross-LFO unit tests cover Speed + Amplitude shared params, not the full shared choice/int set (waveform, lag, etc.).
  evidence: Blind Hunter; sufficient for this rule change; broaden only if displayName drift becomes a regression risk.

## Deferred from: quick-dev spec-v1-polish-controls-footer (2026-07-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-v1-polish-controls-footer.md`
  summary: No automated unit/GUI regression tests for ComboBox open-flag fail path, ROM footer clear/hover, or Bank Utility Matrix-6 lock.
  evidence: Review Blind Hunter; verification remains Standalone + Matrix-Simulator manual and existing PatchManager ROM handler tests.

## Deferred from: code review of v1-2-device-connection-and-ports (2026-07-25)

- `DeviceMemoryLimits::resolve(kUnknown)` still returns Matrix-1000 limits — known Project Map warning; V1.2 locks Unknown via CompareLockBinder / outbound gate instead of neutral limits.
- Brief Header combo can show an older port than APVTS under rapid port-id changes before `callAsync` runs (`PluginEditor.cpp` property listener).
- Interactive MIDI From/To open failure leaves a short window with previous port closed and no Device Inquiry refresh until onChange restores the prior selection.
- `EditorOutboundGate::maySendEditorSysEx` is not wired into production `sendSysExWithDelay` / queue drain; Device Inquiry remains ungated by design; allow predicates still use `isEditorOutboundAllowed`.
- No MidiManager end-to-end inquiry-success fixture asserting Unknown → lock/footer (decoder/registry + Matrix-Simulator Unknown Device cover the live path).

## Deferred from: code review of v1-1-unsaved-navigation-consistency (2026-07-25)

- Mid-window dump abort uses full-buffer `memcmp` after APVTS sync: host automation or parameter SysEx echo during the settle window can false-abort a good dump (keeps edits + dirty + footer). Accepted V1 strictness vs silent overwrite; revisit only if false aborts show up in real use.
- `normalizeNameEncoding` is applied on dump/file load and `captureCleanSnapshot`, but PluginProcessor construction and DAW-restore still `captureSnapshot` without normalizing. Residual false-dirty risk outside the story’s dump/load navigation path.

## Deferred from: code review of u-10-release-gate-prod-audit-sign-off-and-d-062-d-063 (2026-07-24)

- ~~No CI / Release-workflow regression check that fails if `TestComponent` / `Source/GUI/Tests` re-enter Release artefacts — AC2 only required a local nm/strings (or equivalent) proof; consider a workflow hygiene step later.~~ **Resolved 2026-07-25 (v1-3)**: `Scripts/release/check_release_hygiene.py` scans Release artefacts for `TestComponent`; wired in `.github/workflows/release.yml` after build/tests and before codesign/pack.
- No compile-time sync between `JUCE_DEBUG` and CMake `$<CONFIG:Debug>` for sandbox sources — mismatched custom configs could theoretically link-fail; local Debug+Release presets already proven green.
- ~~`CONVENTIONS.md` E2E/GUI testing row still cites Standalone / `TestComponent` without a Debug-only qualifier — AC3 updated `project-context.md` only; align conventions SSOT in a later docs pass.~~ **Resolved 2026-07-25 (v1-3)**: E2E/GUI row states Debug-only harness excluded from Release (D-063).

## Accepted by U-10 aggregate UAT (2026-07-24)

The following Epic U residuals were reviewed as **known acceptable deltas** (cosmetic ±1–2 px / latent non-blocking) under story U-10 policy. See Consolidated Audit Report in `_bmad-output/implementation-artifacts/u-10-release-gate-prod-audit-sign-off-and-d-062-d-063.md`. No layout rewrite unless a later UAT finds a blocking defect.

- **U-5 Body / Shared** — column-chain leftover unchecked; Shared children sized to design width while parent uses `removeFromTop` (harmless at design width).
- **U-6 Patch Edit** — no runtime leftover assert on 5-column / vertical stack; DesignChecks @ 100 % only.
- **U-7 Matrix Mod** — fixed-width strips; non-preset scales can leave ±1–2 px Init vs Paste X drift.
- **U-8 Patch Manager** — undersized Internal/Computer strips clamp via `removeFromLeft` (harmless at design width).
- **U-9 Master Edit** — odd-scale strip sum slack/starve; parent module height vs BaseModulePanel interior ±1 px; unused `sectionHeaderWidth` (latent, not UAT-blocking).

Original review bullets below remain for history; status for U-10-owned residuals: **accepted 2026-07-24** (link: story U-10 audit report).

## Deferred from: code review of u-8-patch-manager-panels-layout-audit (2026-07-24)

- source_spec: `_bmad-output/implementation-artifacts/u-8-patch-manager-panels-layout-audit.md`
  summary: Internal/Computer Patches integer `removeFromLeft` strips clamp to remaining panel width when the panel is narrower than the design control sum, so later controls can shrink instead of keeping full design widths (old absolute `setBounds` overflowed). Harmless while Patch Manager modules are sized to design width; odd/undersized residual scrutiny remains on U-10 (same class as U-5 Shared overhang defer). **U-10 accepted delta (2026-07-24).**
  evidence: Blind Hunter + Edge Case Hunter; InternalPatchesPanel.cpp / ComputerPatchesPanel.cpp resized browser/storage rows.

## Deferred from: code review of u-7-matrix-modulation-panel-layout-audit (2026-07-24)

- source_spec: `_bmad-output/implementation-artifacts/u-7-matrix-modulation-panel-layout-audit.md`
  summary: Fixed-width integer column strip (no last-column remainder absorption) keeps Init @ 248 @ 100 % and aligns Init/Paste on all seven UI Scale presets; at some non-preset scales successive `scaledInt` can leave ±1–2 px leftover so bus Init X and section Paste X diverge. Residual odd-scale scrutiny already owned by U-10 (same class as U-5/U-6 leftover defers). **U-10 accepted delta (2026-07-24).**
  evidence: Blind Hunter + Edge Case Hunter; ModulationBusRowLayout.h, ModulationBusCell.cpp, MatrixModulationPanel::layoutSectionActionButtons.

## Deferred from: code review of u-6-patch-edit-panels-layout-audit (2026-07-24)

- source_spec: `_bmad-output/implementation-artifacts/u-6-patch-edit-panels-layout-audit.md`
  summary: No runtime assert that five-column last-column width ≈ scaled childW, or that PatchEditPanel vertical stack leftover ≈ 0 after four `removeFromTop` strips. DesignChecks cover @100 % identities; odd-scale residual scrutiny remains on U-10 (same class as U-5 Body leftover defer). **U-10 accepted delta (2026-07-24).**
  evidence: Blind Hunter + Edge Case Hunter; PatchEditFiveColumnLayout.h, PatchEditPanel.cpp.

## Deferred from: code review of u-5-body-shell-padding-separators-and-column-gaps (2026-07-23)

- source_spec: `_bmad-output/implementation-artifacts/u-5-body-shell-padding-separators-and-column-gaps.md`
  summary: SharedPanel still sizes Matrix Mod / Patch Manager children with scaled `dims_.width` while vertical placement uses `removeFromTop` rectangles. Harmless while BodyPanel sizes Shared to the matching design width; children can overhang only if Shared itself is truncated. **U-10 accepted delta (2026-07-24).**
  evidence: Blind Hunter + Edge Case Hunter; SharedPanel.cpp resized.

- source_spec: `_bmad-output/implementation-artifacts/u-5-body-shell-padding-separators-and-column-gaps.md`
  summary: BodyPanel `removeFromLeft` column chain leaves any remainder (or shortfall on Master Edit) unchecked — no `jassert` that leftover width ≈ 0 after the five segments. Compile-time DesignChecks cover design identity; runtime odd-scale leftover detection deferred (U-10 aggregate UAT). **U-10 accepted delta (2026-07-24).**
  evidence: Blind Hunter + Edge Case Hunter; BodyPanel.cpp resized.

## Deferred from: code review of u-4-footer-panel-layout-audit (2026-07-22)

- source_spec: `_bmad-output/implementation-artifacts/u-4-footer-panel-layout-audit.md`
  summary: Pathological footer paint bounds at extreme/invalid scales — identity min-width lacks jmax(1) floor; oversized padding can empty bounds; iconSize+padding can exceed leftover message width. Pre-U-4 math preserved; normal UI Scale presets unaffected.
  evidence: Blind Hunter + Edge Case Hunter; FooterPanel.cpp paint.

- source_spec: `_bmad-output/implementation-artifacts/u-4-footer-panel-layout-audit.md`
  summary: Icon-to-message spacing reuses chrome padding (iconSize + padding) with no dedicated gap Design token; Figma may want separate inset vs gap. Out of injection-only scope.
  evidence: Blind Hunter; FooterPanel.cpp paint.

## Deferred from: code review of u-3-header-right-cluster-layout-and-sign-off (2026-07-21)

- source_spec: `_bmad-output/implementation-artifacts/u-3-header-right-cluster-layout-and-sign-off.md`
  summary: Newly promoted Header packet Design tokens (left padding, gaps, label/combo/slider/peak widths) have no matching `static_assert`s in DesignChecks.h; existing header checks cover height/logo W/H/font/gap-after only.
  evidence: Blind Hunter; private HeaderPanel constants also lacked ÷4 asserts before promotion.

- source_spec: `_bmad-output/implementation-artifacts/u-3-header-right-cluster-layout-and-sign-off.md`
  summary: Other planning artifacts still cite HeaderPanel height 32 (e.g. u-0-figma-tokenize-and-design-reconciliation.md); AC4 only updated u-0-zone-dimension-tables.md and project-context.
  evidence: Blind Hunter; out of AC4 file list.

- source_spec: `_bmad-output/implementation-artifacts/u-3-header-right-cluster-layout-and-sign-off.md`
  summary: `logoPopupColumnWidth` is filled on HeaderPanelDimensions but HeaderLogoPopupMenu still hard-wires Design `kLogoPopupColumnWidth`; AC2 marked injection optional and Completion Notes deferred the wire-up.
  evidence: Blind Hunter + Acceptance Auditor; intentional optional deferral.

## Deferred from: code review of u-13-combobox-popup-infrastructure-dedup (2026-07-21)

- ~~ComboBox can leave `isPopupOpen_` stuck true if `ScrollablePopupMenu::show` / `MultiColumnPopupMenu::show` early-returns after `notifyPopupOpened` (null top-level, or empty items race).~~ **Resolved 2026-07-25 (v1 polish controls/footer)**: open notify moved after empty/null guards inside both `::show` (Hierarchical order); `ComboBox::showPopupAsynchronously` no longer notifies before `show`.
  evidence: Blind Hunter + Edge Case Hunter; `ComboBox.cpp` `showPopupAsynchronously`.

## Deferred from: code review of 9-2-unsaved-edit-confirmation-dialog (2026-07-20)

- source_spec: `_bmad-output/implementation-artifacts/9-2-unsaved-edit-confirmation-dialog.md`
  summary: ~~After dirty Continue on internal navigation, `loadCurrentPatchFromDevice` can bail (`!isDeviceDumpAvailable` / failed dump) leaving advanced bank/patch coordinates with edits already accepted for discard.~~ **Resolved 2026-07-25 (v1-1)**: pending-load stash + coordinate rollback on dump unavailable / empty / wrong-size; dirty kept; no `onPatchLoaded`.
  evidence: Blind Hunter; pre-existing async dump pattern; FR-51 gate correctly runs before request.

- source_spec: `_bmad-output/implementation-artifacts/9-2-unsaved-edit-confirmation-dialog.md`
  summary: ~~Edits made between dirty Continue and async dump completion are overwritten then `captureCleanSnapshot` marks clean with no second FR-51 warning.~~ **Resolved 2026-07-25 (v1-1)**: pending-load generation + buffer-at-request compare; mid-window edits abort apply, restore coords, keep dirty, footer.
  evidence: Blind Hunter; pre-existing settle window on async dump callback.

- source_spec: `_bmad-output/implementation-artifacts/9-2-unsaved-edit-confirmation-dialog.md`
  summary: PASTE still uses `pushPatchModelToApvtsWithSuppress(..., nullptr)` for PatchNameSyncer; post-paste dirty compare can skew vs INIT path that now syncs the name.
  evidence: Blind Hunter; pre-existing PASTE path; AC intentionally excludes FR-51 modal for PASTE.

- source_spec: `_bmad-output/implementation-artifacts/9-2-unsaved-edit-confirmation-dialog.md`
  summary: ~~Name-reconciliation Cancel after user already Continued through dirty + Mutator history Discard cannot restore history — Cancel only reverts combo selection.~~ **Resolved 2026-07-25 (v1-1)**: Discard/Export no longer call `resetSessionForPatchLoad` in the gate; history clears only via `onPatchLoaded` after successful apply.
  evidence: Blind Hunter; pre-existing composition of sequential gates.

- source_spec: `_bmad-output/implementation-artifacts/9-2-unsaved-edit-confirmation-dialog.md`
  summary: ~~`lastCommittedComputerPatchesSelectedId_` defaults to 0 until a successful load/reset path remembers an id; early Cancel revert target can be wrong.~~ **Resolved 2026-07-25 (v1-1)**: seed committed id from current non-sentinel selection before OPEN / Prev-Next navigation.
  evidence: Blind Hunter; bootstrap edge.

- source_spec: `_bmad-output/implementation-artifacts/9-2-unsaved-edit-confirmation-dialog.md`
  summary: INIT always captures a clean snapshot after `initFullPatch`, including fallback/invalid template landing.
  evidence: Blind Hunter; intentional for FR-51 smoke after INIT (completion notes). Out of v1-1 scope.

- source_spec: `_bmad-output/implementation-artifacts/9-2-unsaved-edit-confirmation-dialog.md`
  summary: Broader automated coverage still missing for OPEN Cancel folder+selection restore, NumberBox+chained dirty gate, and never-warn vs real modal (beyond handler-level Prev/Next Cancel regression test).
  evidence: Blind Hunter; T5 left some paths as optional / smoke. OPEN Cancel covered in 9.2 / v1-1 handler tests; NumberBox+modal still manual/smoke.

## Deferred from: code review of spec-8-4-virtual-instrument-registration-and-bus-layout (2026-07-19)

- source_spec: `_bmad-output/implementation-artifacts/spec-8-4-virtual-instrument-registration-and-bus-layout.md`
  summary: ~~When device is detected but type is Unknown (neither Matrix-1000 nor Matrix-6/6R), gray the entire GUI and show an explicit footer — product rule confirmed in 8-4 review; out of 8-4 scope (MASTER keep allowlist; footer wording patched in 8-4).~~ **Resolved 2026-07-25 (v1-2)**: family+unknown member reaches `deviceDetected` + `deviceType=Unknown`; `CompareLockBinder` / outbound gate lock supported-device-only; distinct footer `kUnsupportedMatrixDeviceFooter`.
  evidence: Decision 1 resolution 2026-07-19; follow-up story / correct course.

- source_spec: `_bmad-output/implementation-artifacts/spec-8-4-virtual-instrument-registration-and-bus-layout.md`
  summary: `MidiManager::updateDeviceStatus` sets `deviceDetected` before `deviceType`, so new MASTER/Audio From listeners can briefly see detected+stale/unknown type.
  evidence: Blind Hunter; pre-existing property order, surfaced by 8.4 listeners.

- source_spec: `_bmad-output/implementation-artifacts/spec-8-4-virtual-instrument-registration-and-bus-layout.md`
  summary: ~~`MidiManager::sendMaster` still gates only on editor outbound (`deviceDetected`), not `isMasterEditAllowed`; defense-in-depth hardening if new call sites appear.~~ **Resolved 2026-07-25 (v1-3)**: `sendMaster` fail-closes via `isMasterEditOutboundAllowed` / `MasterEditGate`; unit coverage for Matrix-6 / Unknown / undetected.
  evidence: Blind Hunter; current INIT/parameter paths already gated upstream.

- source_spec: `_bmad-output/implementation-artifacts/spec-8-4-virtual-instrument-registration-and-bus-layout.md`
  summary: Unit coverage stops at pure helpers (`preferredAudioFromKind` / `isMasterEditAllowed`); no harness that `PluginProcessor` skips mapper/dispatch or INIT no-ops on M-6.
  evidence: Acceptance Auditor + Blind Hunter; helper tests lock the shared predicate.

## Deferred from: code review of spec-9-1-dirtypatchtracker (2026-07-19)

- source_spec: `_bmad-output/implementation-artifacts/spec-9-1-dirtypatchtracker.md`
  summary: ~~PatchModel name encode (`setName` 7-bit ASCII) vs decode (`getName` 6-bit Matrix) asymmetry can mark dirty after hardware dump capture then APVTS name round-trip with no user rename; Story 9.2 capture/sync paths should account for this.~~ **Resolved 2026-07-25 (v1-1)**: `PatchModel::normalizeNameEncoding` on dump/file load and before `captureCleanSnapshot`; unit regression locks 6-bit → clean APVTS round-trip.
  evidence: Blind Hunter; `PatchModel.cpp` setName/getName; pre-existing, not introduced by DirtyPatchTracker.

## Deferred from: quick-dev review of spec-9-1-dirtypatchtracker (2026-07-19)

- source_spec: `_bmad-output/implementation-artifacts/spec-9-1-dirtypatchtracker.md`
  summary: PluginProcessor owns DirtyPatchTracker but exposes no getter and has no production captureSnapshot call sites (load/save/STORE); Story 9.2 must wire access and snapshot refresh.
  evidence: Blind Hunter + Edge Case Hunter; intentional 9.1 Ask First default left capture out of handlers; member only constructed in PluginProcessor init list.

- source_spec: `_bmad-output/implementation-artifacts/spec-9-1-dirtypatchtracker.md`
  summary: Story 9.2 capture sites must sync APVTS→PatchModel (mapper + PatchNameSyncer) before captureSnapshot so the baseline matches live UI state.
  evidence: Edge Case Hunter; captureSnapshot stores whatever bytes are in the model; unsynced capture can skew dirty checks until handlers define sync-before-capture.

## Deferred from: code review of spec-compare-copy-button-red-active-text (2026-07-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-compare-copy-button-red-active-text.md`
  summary: Story 7-5 still tells agents not to use `setToggleState` because Button `textOn` was not red — that guidance is now obsolete.
  evidence: `7-5-bank-utility-ui-wiring.md` Design Notes; Bank Utility still uses look overrides instead of toggle-on.

## Deferred from: quick-dev plugin-patch-push-edit-buffer hardware UAT (2026-07-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-plugin-patch-push-edit-buffer.md`
  summary: ~~Matrix-1000 0x0D inaudible~~ **Resolved 2026-07-17**: missing literal header byte `0` after opcode `0DH` (encoder emitted 274-byte message). Docs + encoder restored to `F0 10 06 0D 00 …` (275 bytes). Hardware re-UAT still recommended for audible Mutate/INIT on RAM and ROM.
  evidence: Official Oberheim manual + Edit Buffer Lab round-trip (WITH `0` ≈ name-only diffs; WITHOUT `0` = massive misalignment). Code fix: `SysExEncoder::buildHeader` + `kPatchToEditBufferMessageLength` + `sendFullPatchForAudition` → 0x0D on M-1000.

## Deferred from: code review of spec-plugin-patch-push-edit-buffer (2026-07-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-plugin-patch-push-edit-buffer.md`
  summary: No dedicated MidiManager unit test for sendFullPatchForAudition (null / branch / enqueue).
  evidence: Blind Hunter; behavior covered only via PatchManager and Mutator harnesses.

- source_spec: `_bmad-output/implementation-artifacts/spec-plugin-patch-push-edit-buffer.md`
  summary: History audition / Compare Mutator paths still assert combined full-patch SysEx counts, not exclusive 0x0D vs 0x01 opcodes.
  evidence: Blind Hunter; Mutate and Retry now have opcode asserts; remaining push paths still use broadened countPatchSysExMessages.

## Deferred from: quick-dev plugin-patch-push-edit-buffer (2026-07-17)

- source_spec: none
  summary: DirtyPatchTracker + unsaved-edit confirmation modal (FR-51 / Epic 9) before navigating away from an edited patch.
  evidence: Split from edit-buffer SysEx alignment quick-dev; Guillaume chose [S] — keep modal for Epic 9 (`9-1-dirtypatchtracker`, `9-2-unsaved-edit-confirmation-dialog`).

## Deferred from: code review of spec-computer-patches-open-auto-select-first (2026-07-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-open-auto-select-first.md`
  summary: Mutator history gate Cancel after Open can leave combo on first file while the edit buffer stays on the previous patch (same pattern as manual combo load cancel; Open makes it more frequent).
  evidence: Blind Hunter; Open commits scan + `kSelectPatchFile=1` before `confirmPatchContextChange`; cancel aborts load without reverting selection.

## Deferred from: quick-dev computer-patches-open-auto-select-first (2026-07-17)

- source_spec: none (clarified during quick-dev; implement with Epic 9)
  summary: FR-51 / DirtyPatchTracker — before OPEN (and other navigation that would replace the current patch), if the loaded patch has unsaved edits, show a two-button modal: **Cancel** (abort Open, keep editing so the user can STORE or SAVE AS themselves) and **Continue** (discard unsaved edits and proceed with Open). No in-modal save path.
  evidence: Product intent captured in quick-dev; DirtyPatchTracker and FR-51 dialog are still backlog (`9-1-dirtypatchtracker`, `9-2-unsaved-edit-confirmation-dialog`). OPEN today has no dirty gate; auto-load-after-Open increases the need for this guard. Prefer Cancel/Continue over a Save-first modal so STORE vs SAVE AS stays user-chosen.

## Deferred from: code review of 6-17-history-prev-next-and-compact-action-labels (2026-07-16)

- **No end-to-end test for APVTS stamp → handler → selection → audition chain** — Unit tests cover `advanceHistorySelection` on the engine and handler→mock engine only; the thin-panel property stamp path is unverified end-to-end.
- **Panel `countFlatHistoryEntries` duplicates engine flat-order logic via APVTS mirrors** — GUI counts retry-list mirrors while Core walks `MutationHistoryStore`; drift risk if mirror format changes. Normal `syncHistoryUiProperties` path keeps them aligned today.

## Deferred from: code review of 1-6-wire-patch-name-display (2026-07-16)

- **Public `getPatchNameDisplay()` remains an APVTS bypass** — Pre-existing accessor; story 1-6 kept the widget API unchanged. External `setPatchName` can paint a name that drifts from `apvts.state["patchEditPatchName"]` until the next listener fire. Revisit if a future editor or handler starts calling it.

## Deferred from: spec-patch-mutator-mutate-disabled-without-module-toggle (2026-07-15)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-mutate-disabled-without-module-toggle.md`
  summary: Dual “any module enabled” encodings (MutationRecipe fields vs ValueTree toggle-ID table) can drift if a toggle is added later.
  evidence: Blind Hunter; `hasAnyModuleEnabled` and `anyRecipeModuleToggleEnabled` / `buildRecipeFromApvts` are parallel maps.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-mutate-disabled-without-module-toggle.md`
  summary: No automated test covers PluginProcessor live listener path that refreshes mirrors on toggle change.
  evidence: Blind Hunter; unit tests call `refreshActionEnabledMirrors` directly after setProperty.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-mutate-disabled-without-module-toggle.md`
  summary: PatchMutatorPanel keeps a separate hand-maintained recipe enable-ID list for UI hydration.
  evidence: Blind Hunter; pre-existing fork with Core toggle tables; out of oneshot scope to consolidate.

## Deferred from: spec-patch-mutator-amount-random-range (2026-07-15)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-amount-random-range.md`
  summary: Fresh-session Mutate can still feel dead when all module toggles remain off (defaults false) even with Amount/Random > 0.
  evidence: Spec Ask First / Design Notes; A×R no-op is fixed but algorithm “no change” path with empty module mask remains a smoke-test ambiguity. *Superseded for UX greying by spec-patch-mutator-mutate-disabled-without-module-toggle (button disabled + engine footer); leave until next persistence cleanup if still relevant.*


- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-amount-random-range.md`
  summary: Deduplicate Amount/Random floor/default literals across descriptors, session init, panel hydrate, and buildRecipeFromApvts.
  evidence: Review found parallel 50/25/1 constants; not user-facing, risk only on future default retune.

## Deferred from: code review of 6-16-matrix-mod-recipe-toggle (2026-07-15)

- **No automated History-row geometry assert for MM under L2 / CLEAR=20** — AC #4 and manual UAT cover scale 1.0 and non-1.0; no registry/unit lock on EXPORT trailing edge or MM×L2 x-alignment. Same manual-smoke class as prior Mutator layout stories.

## Deferred from: story 6-16-matrix-mod-recipe-toggle (2026-07-15)

- **FR-30 / planning copy still says “ten module toggles”** — recipe now has eleven enables (D1…L2 + MM). Epics FR prose and older stories keep “ten” as historical Patch Edit count; MM is the separate Matrix Mod gate. Update consumer-facing FR wording when next editing PRD/addendum for Epic 6.

## Deferred from: spec-patch-mutator-history-control-widths (2026-07-15)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-history-control-widths.md`
  summary: Manual UAT — verify closed HISTORY shows full `M99-R99` at 100% and 150% scale without clipping.
  evidence: Closed ComboBox text area is ~41 px after padding/chevron; no automated GUI metric test ties worst-case label to `kPatchMutatorHistory = 56`.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-history-control-widths.md`
  summary: Manual UAT — verify MUTATE/RETRY/COMPARE labels remain readable at 48 px button width.
  evidence: Buttons paint centered with no ellipsis; COMPARE (7 chars) is the tightest case after 52→48 shrink.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-history-control-widths.md`
  summary: Reconcile planning docs (epics 6-14/6-15, U-12) still documenting 48 px History/slider width.
  evidence: Atoms now use 56 px; stale AC text risks partial revert on future stories.

## Deferred from: code review of 6-15-history-combobox-popup-ux (2026-07-15)

- ~~**Duplicated `CustomScrollBar` in `HierarchicalPopupMenu`** — ~copy of `ScrollablePopupMenu` thumb/timer/wheel math; story 6-15 allowed reuse patterns without full U-13 DRY. Extract shared helper in U-13.~~ **Cleared by U-13** (`PopupMenuCustomScrollBar` + scroll models).
- ~~**Permanent 20 Hz scrollbar timers while hierarchical popup is open** — inherited from ScrollablePopupMenu CustomScrollBar pattern (`startTimerHz(20)` + idle `repaint`); fix with shared scroll infra in U-13.~~ **Cleared by U-13** (event-driven repaint only).

## Deferred from: code review of 6-14-patch-mutator-hierarchical-history-combobox (2026-07-15)

- **Fragile Mxx/Rxx index parsing via `substring(1,3)`** (`PatchMutatorPanel.cpp`) — inherited from 6.6 dual-combo label convention; bogus labels → index 0.
- **No automated tests for hierarchy cache / defer / `onBeforeShowPopup`** — panel UI risk paths covered only by manual smoke.
- **No automated layout/scale assertions for COMPARE alignment** — AC #5 relies on manual smoke at 0.5 / 1.0 / 1.5.
- **Unguarded short/non-numeric mutate labels** (`PatchMutatorPanel.cpp:645`) — same pre-existing label contract as above.

## Deferred from: code review of 7-8-header-footer-shell-and-persistence (2026-07-14)

- **Hand-maintained parameter ID collection in `SessionPersistencePolicy`** — new modules/parameters must be added manually to `collectManagedParameterIds()`; omission silently defeats strip policy.
- **`RampPortamentoPanel` hard-coded `getParameterCellAt(7)`** — LEGATO PORTA graying tied to layout index; reordering cells breaks rule without compile failure.
- **`GrayedControlHelper` direct APVTS footer writes** — uses `setProperty` on `uiMessageText`/`uiMessageSeverity` instead of `ExceptionPropagator`; spec allows thin wrapper.

## Deferred from: code review of 7-6-internal-patches-panel-wiring (2026-07-14)

- ~~**Footer ROM persiste après retour banque RAM**~~ **Resolved 2026-07-25 (v1 polish controls/footer)**: exact-string clear of ROM footer when `romPasteStoreBlocked_` goes true→false.
- ~~**Hover footer absent si curseur déjà sur bouton au blocage ROM**~~ **Resolved 2026-07-25 (v1 polish controls/footer)**: after rewire while blocked, show ROM footer if Init/Paste/Store already `isMouseOver()`.
- **Smoke manuel Standalone non documenté (AC9 partiel)** — UAT reporté à Guillaume par politique projet ; pas de preuve dans le diff de revue.

## Deferred from: code review of 7-11-internal-patches-init-sysex-device-rules (2026-07-14)

- **Footer succès INIT affiché avant envoi MIDI / si `midiManager_` null** — pattern hérité de 7.3 (INIT éditeur-only) ; pas de requirement spec sur cohérence footer ↔ livraison MIDI.
- **Pas de garde « port MIDI ouvert » avant enqueue** — identique à `sendPatch` ; erreur via `lastError` au moment de l’envoi effectif.
- **`apvtsToBuffer()` sans vérification de succès** — même pattern que PASTE/STORE.
- **`getCurrentPatch()` non clampé** — même pattern que PASTE/STORE ; M-6 borné 0–99.
- **Type device `kUnknown` → branche M-1000 / 0x0D** — résolution DeviceMemoryLimits pré-existante, hors périmètre 7-11.
- **Pas de tests unitaires `MidiManager::sendPatchToEditBuffer`** — AC5 couvre encodeur + handler ; pas exigé par la story.

## Deferred from: code review of 11-3-ci-build-time-optimizations (2026-07-11)

- **PRs de fork — l’auteur ne peut pas ajouter `ci-full` sans maintainer** — limitation GitHub Actions ; documenter dans CONTRIBUTING si friction observée.

## Deferred from: code review of 11-2-cd-release-pipeline (2026-07-11)

- **Dry-run E2E (push tag réel + assets GitHub Release)** — post-merge maintainer après configuration des secrets ; déjà documenté story L187.
- **Windows Authenticode non signé pour v1** — choix spec ; documenté CONTRIBUTING comme acceptable pour distribution gratuite / source-available.
- **macOS arm64-only en CI (pas universal)** — **superseded** by `spec-ci-macos-intel-release-and-docs.md` (2026-12-04): Release CI now ships a **second** ZIP (`macOS-x86_64`) alongside `macOS-arm64`; still not a universal binary. PR `build-and-test.yml` remains arm64-only.
- **Pins pytest/PyYAML sans borne supérieure** — dette mineure reproductibilité locale/CI.

## Deferred from: code review of 7-5-bank-utility-ui-wiring (2026-07-11)

- **Matrix-6/6R Bank Utility graying UAT not exercised** — smoke item 6 blocked (no M-6 hardware); device-type simulation harness backlog (UAT grid Appendix C); code path review only in Story 7-5 review.
- **AC #9 build/test gate not re-run in code review** — Dev Agent Record claims 1830 tests + macOS targets green; no independent re-verification in review session.

## Deferred from: code review of 11-1-ci-multi-platform-build-and-tests (2026-07-11)

- **Hard-coded test_binary paths per OS in CI workflow** — fragile if CMake output layout changes; consider ctest or artifact discovery later.
- **COPY_* CACHE FORCE may retain stale copy flags on local reconfigure** — CI mitigated by fresh checkout each run.
- **CONTRIBUTING.md entire TOC uses claude.ai URLs instead of in-repo anchors** — pre-existing; fix holistically in doc hygiene pass.
- **Thread::sleep(50) in MidiManagerTests queue timing** — pre-existing potential CI flakiness under load.
- **Personal Dropbox artefact paths in CMakeUserPresets.json** — copy disabled in CI; optional ci-* presets deferred.
- **MIDI-dependent tests skip silently when no output device** — acceptable for AC3 headless CI; mock coverage deferred.

- **Panel M change leaves R list stale until processor hook** — resolved 1+2: sync reads APVTS in 6.6; 7.4 processor calls `syncHistoryUiProperties` on `kSelectedM` change for full panel UX.

## Deferred from: code review of 7-4-mutatoractionhandler (2026-06-20)

- **`actionHooks.onPatchLoaded` copied before assignment** — pre-existing Epic 6 ordering; patch load clear works via PatchManagerActionHandler until engine needs the hook directly.

## Deferred from: code review of 6-13-clear-history-on-patch-load (2026-06-20)

- **Hook contract for future synth load not documented in source** — AC #9 contract in story markdown; optional comment on `ActionExecutionHooks::onPatchLoaded` when `requestCurrentPatch` is implemented.
- **Handler hook test covers select-file load only** — Prev/Next navigation uses same `applyLoadedPatchToApvtsAndSynth`; redundant path test unless regression fear.
- **No PluginProcessor integration test for engine + hook wiring** — story AC #12 limits scope to engine/handler unit tests; composition-root test deferred to 7.4.
- **`getCurrentPatchNumberForMutator()` silent fallback to patch 0** — pre-existing APVTS default pattern; clamp/validate when 7.4 wires mutator actions.

## Deferred from: code review of 6-12-recipe-persistence-and-action-enabled-states (2026-06-20)

- **Recipe property IDs maintained in three separate lists** — add/remove toggle requires edits in `MutatorSessionPersistence.h`, `PatchMutatorPanel::isRecipeProperty`, and toggle binding table.
- **Engine `MutationHistoryStore` not cleared on session load** — story scopes engine wiring to 7.4; APVTS ephemeral reset sufficient for UI until then.
- **Four processor methods are one-line passthroughs** — mirrors clipboard init pattern; thin wrappers acceptable.
- **`recipeHydrating_` not RAII-guarded** — no exceptions in JUCE UI callbacks.
- **No amount/random clamp on session load** — engine clamps at mutation time; matches other APVTS property init patterns.
- **Combo selection change does not refresh enabled mirrors** — requires engine/handler wiring (7.4) on `kSelectedM` change.
- **Limit tests inject store directly** — spec test table allows harness store manipulation for mirror predicate matrix.

## Deferred from: code review of 6-11-mutator-export-layout (2026-06-20)

- **Partial export fail-fast leaves prior files on disk** — v1 spec explicit; no rollback required.
- **Re-export overwrite behavior undefined** — out of scope v1; document or handle in future export UX story.
- **Non-writable folder tests use nonexistent path, not read-only directory** — test hardening; CI may not cover permission-denied scenario.
- **No tests for mid-batch export failure / orphan output** — v1 fail-fast policy documented in spec; add when rollback story exists.

## Deferred from: code review of 6-10-historydefrag-on-limit (2026-06-20)

- **`HistoryDefragService::defrag()` exceeds 15-line function limit** — architecture guideline; extract compaction loop helper when touching service again.
- **`PatchMutatorEngine::defragHistory()` exceeds 15-line function limit** — same architecture guideline; optional refactor in focused cleanup pass.

## Deferred from: code review of 6-9-delete-and-clear-history (2026-06-20)

- **`deleteSelected()` / `resolveSelectionAfterDelete()` exceed ≤15-line convention** — helpers are correct and match spec algorithm; optional refactor in a focused cleanup pass.

## Deferred from: code review of 6-8-compare-mode (2026-06-20)

- **DELETE/CLEAR during compare may restore stale `compareSavedM_`/`compareSavedR_`** — story 6.9 compare exit side-effects.
- **Initial snapshot not reset on patch load / history clear without mutate** — story 6.13 clear-on-patch-load.
- **`pushResultToEditorAndSynth` return value ignored on compare enter/exit** — pre-existing 6.4–6.7 pattern; revisit if handler propagates push failures.

## Deferred from: code review of 6-7-history-selection-audition-with-debounce (2026-06-20)

- **Debouncer pending callback dropped on destruction** — `stopTimer()` only; acceptable for 6.7; 7.4 handler lifetime must outlive debouncer or add explicit cancel.
- **No mutate→audition integration test for AC #2 double-SysEx scenario** — idempotent memcmp path tested via double `auditionSelectedHistoryEntry()`; full mutate→sync→audition chain deferred.
- **No message-thread assertion on `ComboboxPatchSendDebouncer::schedule()`** — matches existing `MatrixModSysExCoalesceTimer` pattern; document at 7.4 wiring.

## Deferred from: code review of 6-6-history-m-and-r-ui-properties (2026-06-20)

- **`auditionSelectedHistoryEntry()` stub** — story 6.7 audition SysEx.
- **`syncHistoryUiProperties` after delete/clear/export** — stories 6.9+ store mutations.
- **Preset migration `patchMutatorHistory` → M/R properties** — brownfield, no migration story.
- **`resolveAuditionBuffer` non-const side-effect** — intentional AC#4 apply-before-resolve.
- **`applySelectionFromApvts` skip when `kSelectedM` absent** — preserves `setAuditionSelection()` for 6.4/6.5 tests.
- **`resolveSelectedRootIndex()` caller contract** — safe today because `retry()` calls apply first.
- **`kCompareActive` not consumed by panel** — story 6.8 COMPARE toggle.
- **No GUI panel tests** — AC#8 scoped to engine unit tests.
- **DAW reload APVTS mirrors vs empty session store** — story 6.13 clear-on-patch-load.
- **Corrupt/malformed APVTS / non-integer property coercion** — host edge cases.
- **24px combo width clipping** — minor UX.
- **Descriptor registration vs manual panel combo wiring** — existing project pattern.

## Deferred from: code review of 6-4-mutate-action (2026-06-19)

- **Constructor 7 parameters vs Clean Code 3-param limit** (`PatchMutatorEngine.h:33-39`) — Guillaume chose option 3: defer `PatchMutatorEngineDeps` struct to Story 7.4 composition root; keep seven DI args for 6.4 as spec-written.
- **`mutate()` exceeds 20-line orchestration limit** (`PatchMutatorEngine.cpp:72-137`) — style debt; extract early-return helpers in a focused cleanup pass.
- **No documented thread-safety contract on `PatchMutatorEngine`** (`PatchMutatorEngine.h`) — message-thread assumption matches other Core services; document when Story 7.4 wires processor.
- **Silent fallback to live patch when history entry missing** (`PatchMutatorEngine.cpp:241-255`) — defensive; store should stay internally consistent.
- **Negative `getCurrentPatchNumber()` not rejected before `sendPatch`** (`PatchMutatorEngine.cpp:263-268`) — `jlimit(0,255)` clamps; callback contract owned by 7.4 composition root.

## Deferred from: code review of 6-2-mutationhistorystore-two-level-mr (2026-06-19)

- **Full `Matrix-Control_Tests` target not green** — pre-existing `MidiActivityTrackerTests` failure; all 11 `MutationHistoryStore` tests pass.
- **`getInitialSnapshot()` without prior `setInitialSnapshot()`** — returns zero buffer; AC #3 provides `hasInitialSnapshot()` guard; caller contract (Story 6.8 engine).
- **`isRetrySlotsFull` / `peekNextRetryIndex` on missing root** — indistinguishable from “capacity available”; engine must call `hasRoot` first (Story 6.4+).
- **`rootCount()` O(n) and redundant sort** — acceptable v1; worst-case ~2.7 MB RAM per architecture note.

## Deferred from: code review of 6-1-mutationalgorithm-specification (2026-06-19)

- **Golden vectors lack pinned output hex** — Owner sign-off 2026-06-19 accepted deferred pinning to Story 6.4 per GV-04 note; AC #7 literal "expected output" not fully met in appendix.

## Deferred from: Internal Patches startup policy (2026-06-19)

- **Persist bank/patch in session for display-only recall** — rejected; hardware state unknown at launch. Policy: always 0/00. See `spec-internal-patch-startup-coordinates.md`.
- **Read current bank/patch from Matrix-1000 at startup** — no reliable SysEx query in v1; would supersede 0/00 policy if added later.

## Deferred from: code review of 4-6-previous-and-next-file-navigation (2026-06-19)

- **Appel direct `handleLoadSelectedPatchFile` quand id inchangé (N==1)** (`PatchManagerActionHandler.cpp:165-166`) — déviation documentée du libellé tâche « advance only » ; justifiée par le no-op JUCE `setProperty` ; conforme AC#3.
- **Pas de test GUI `syncSelectionFromApvts`** (`ComputerPatchesPanel.cpp:67-68`) — aucune infra de tests panel ; listener vérifié par inspection.
- **Tests simulent le dispatch `kSelectPatchFile` manuellement** (`PatchManagerActionHandlerTests.cpp:289-301`) — limitation harness ; chaîne PluginProcessor non intégrée.
- **`advanceComputerPatchesSelection` ~19 lignes** (`PatchManagerActionHandler.cpp:376-394`) — dette style mineure (limite 15 lignes).
- **Section BMad titres dans `CONVENTIONS.md`** — hors périmètre story 4.6 ; à committer séparément.

## Deferred from: code review of 4-5-import-name-reconciliation (2026-06-19)

- **CONVENTIONS.md hors périmètre story** — section BMad titres agents ajoutée dans le même diff que le chargement 4.5 ; à committer séparément.
- **`AlertWindow::runModalLoop` synchrone** (`PluginEditor.cpp:132`) — premier modal du projet ; migration async JUCE 8 reportée.

## Deferred from: code review of 4-4-save-with-filename-injection (2026-06-19)

- **SAVE AS outside library folder** — no combobox entry after save; spec v1 allows any folder, rescan stays on library path only.
- **Long disk filename vs 8-char injected name** — intentional FR-28 / D-025 divergence per story dev notes.
- **`ensureSyxExtension` unused** — dead API added but not wired; low impact cleanup.


- **Lacunes de tests optionnelles** — remplacement explicite AC #7, intégration `PluginProcessor::setStateInformation`, assert `kScanRevision` plus fort ; conformité AC validée par l'auditeur.
- **Chemins absolus non portables entre machines** (`PatchManagerActionHandler.cpp:241`) — v1 AD-7 / D-010 ; chemins relatifs ou bookmarks hors périmètre.
- **Scan synchrone sur `setStateInformation`** (`PluginProcessor.cpp:565`) — acceptable v1 selon story 4.1.
- **`handleOpenPatchFolder` 16 lignes** (`PatchManagerActionHandler.cpp:230`) — dette style mineure (limite 15 lignes story).
- **Chemin whitespace / relatif / XML corrompu non validé** (`PatchManagerActionHandler.cpp:249`) — entrées manuelles improbables.
- **`kScanRevision` via `getMillisecondCounterHiRes()`** — pattern hérité story 4.2 ; collision théorique même tick.

## Deferred from: code review of 4-2-combobox-sentinel-states (2026-06-19)

- **`kScanRevision` uses `getMillisecondCounterHiRes()`** (`PatchManagerActionHandler.cpp:242-245`) — theoretical duplicate if two scans complete in same tick; same project-wide APVTS trigger pattern as 5-3.
- **Lexicographic case-sensitive file sort** (`PatchFileService.cpp:80`) — inherited from Story 4.1; combobox display order follows service cache.

## Deferred from: code review of 4-1-patchfileservice-folder-scan (2026-06-19)

- **Scan synchrone bloque le thread UI** (`PatchFileService.cpp:15-47`) — acceptable v1 selon dev notes story 4.1 ; worker async si bibliothèques volumineuses.
- **Logs `decodePatchSysEx: validation failed` à chaque fichier rejeté** (`SysExDecoder.cpp`) — message pré-existant du décodeur ; bruit en scan bulk.
- **Pas de test d'intégration handler OPEN** (`PatchManagerActionHandlerTests.cpp:198`) — optionnel selon spec story 4.1.
- **`loadFileAsData` sans plafond de taille** (`PatchFileService.cpp:67-72`) — hors périmètre v1.

## Deferred from: code review of 7-3b-bank-utility-unlock-semantics-and-id-rename (2026-06-19)

- **MIDI dupliqué sur navigation prev/next** (`PatchManagerActionHandler.cpp:242-258`, `PluginProcessor.cpp:1220-1221`) — `applyPatchCoordinates` + listener `handlePatchNumberChange` enchaînent deux `syncSelection` ; dette 7.3.
- **Renommage APVTS lock sans migration** (`PluginIDs.h`, `MidiManager.cpp`) — `patchManagerBankLock` → `patchManagerBanksLocked` ; accepté pre-release par spec 7-3b.
- **`kSelectedBank` désynchronisé après navigation cross-banque** (`PatchManagerActionHandler.cpp:242-252`) — UI Bank Utility ; reporté story 7.5.
- **Flags suppress SysEx sans RAII** (`PatchManagerActionHandler.cpp:139-190`) — pattern transversal 7.1/7.2.

## Deferred from: code review of 7-2-moduleactionhandler-i-c-p-and-matrix-mod-init (2026-06-18)

- **AC #8 — suppress-hook order not asserted in unit tests** (`ModuleActionHandlerTests.cpp`) — flags recorded but never expected true-during-push / false-before-dispatch.
- **AC #8 — PATCH init not exercised through `ModuleActionHandler`** (`ModuleActionHandlerTests.cpp:96`) — harness passes `patchModuleInitService_ == nullptr`; init routing, suppress wrap, footer untested at handler level.
- **AC #8 — matrix-mod paste test incomplete vs spec matrix** (`ModuleActionHandlerTests.cpp:215`) — 10× `dispatchBus` only; no `pushBusToApvts` count or bytes 0–103 isolation.
- **AC #8 — footer propagation untested at handler level** — `PatchModuleInitServiceTests` covers service fallback; no APVTS `uiMessageText` / `uiMessageSeverity` assertion via handler.
- **AC #6 partial — `endsWith("Paste")` for module paste routing** (`ModuleActionHandler.cpp:182`) — mitigated by explicit matrix-mod branch + `patchModuleKindFromWidgetId`; replace with explicit Paste ID set when Copy/Paste split debt is addressed.
- **Suppress flags without RAII on exception path** (`ModuleActionHandler.cpp`) — same pattern as 7.1 master/matrix init; ScopeGuard transversal (see 7-1 deferred item).
- **`dispatchModule` rebuilds descriptor vectors each call** (`PatchParameterSysExDispatcher.cpp:19`) — perf micro-optimization; cache or reuse filtered module descriptors if profiling warrants.
- **`PatchModuleInitService.h` includes `ClipboardService.h` for `PatchModuleKind`** (`PatchModuleInitService.h:9`) — Init subsystem coupled to clipboard Services header; extract shared type when layering is next touched.
- **`moduleGroupIdFromPatchModuleKind` on init service used by paste handler** (`ModuleActionHandler.cpp:195`) — paste routing depends on `PatchModuleInitService` for non-init mapping; relocate with Copy/Paste split debt.

## Deferred from: code review of 7-1-actiondispatcher-and-handler-interfaces (2026-06-18)

- **Flags SysEx suppress sans RAII en cas d’exception** (`ModuleActionHandler.cpp:59-68,90-96`) — code migré depuis `PluginProcessor` ; même dette que stories 3-3/3-4 ; ScopeGuard transversal recommandé.
- **Sélection banque sans clamp aux limites device** (`PatchManagerActionHandler.cpp:70-73`) — comportement brownfield préservé ; clamp via `jlimit(limits.minBankNumber(), limits.maxBankNumber(), bankIndex)` si UI Matrix-1000 expose des boutons hors plage.
- **`ModuleActionHandler::handleAction` enchaîne trois sous-handlers** (`ModuleActionHandler.cpp:33-37`) — pattern hérité du processor ; dispatch ciblé par `propertyId` en 7.2+.
- **Garde `endsWith("Init")` trop large pour stubs patch Init** (`ModuleActionHandler.cpp:42-43`) — remplacer par liste explicite des IDs PatchEdit Init en story 7.2.
- **Chaînes brutes `uiMessageText` / `uiMessageSeverity`** (`ModuleActionHandler.cpp:148,153`) — migré tel quel ; utiliser constantes `ExceptionPropagator` lors d’un refactor footer.

## Deferred from: code review of 5-3-matrix-modulation-section-i-c-p-gui (2026-06-18)

- **`valueTreePropertyChanged` without root-tree guard** (`MatrixModulationPanel.cpp:35-41`) — same pattern as `ModuleHeader.cpp`; add `treeWhosePropertyHasChanged != state_` if child trees ever carry colliding property IDs.
- **Millisecond timestamp collision on rapid clicks** (`MatrixModulationPanel.cpp:288-319`) — project-wide APVTS trigger pattern; use counter or `Time::getHighResolutionTicks()` if automation reports dropped actions.
- **±1 px button gap at non-integer UI scales** (`MatrixModulationPanel.cpp:349-353`) — same `scaledInt` add-then-round vs round-then-add drift as `ModuleHeader::layoutInitCopyPasteButtons`; cosmetic only.

## Deferred from: code review of 5-2-module-copy-paste-enable-and-gray-rules (2026-06-18)

- **`patchModuleKindFromWidgetId` maps Paste widget IDs too** (`ClipboardPasteEnabledResolver.cpp`, `PluginProcessor.cpp`) — `endsWith("Copy")` guard prevents false copy today; Story 7.2 must split Copy vs Paste handlers before reusing this lookup.
- **`refreshDeviceLimits()` on clipboard property change** (`InternalPatchesPanel.cpp:324`) — correct button state but unnecessary ROM re-read; narrow to `updatePasteStoreEnabled` when limits unchanged.
- **Duplicated `*PasteEnabled` property ID lists** (`PluginProcessor.cpp`) — `initializeClipboardPasteEnabledProperties` and `refreshClipboardPasteEnabledProperties` maintain separate arrays; single SSOT table would reduce drift risk.
- **MASTER module `*PasteEnabled` properties** — FR-35 matrix-mod graying includes MASTER Paste buttons; no MASTER C/P widgets exist yet (InitOnly layout); wire when MASTER headers get C/P in Epic 7.

## Deferred from: Story 5.2 smoke test — Button disabled paint fix (2026-06-18)

- ~~**`BankUtilityPanel` alpha graying vs `Button` disabled colours**~~ **Resolved 2026-07-25 (v1 polish controls/footer)**: superseded prior “clickable while gray” intent — Bank Utility now uses body-style module lock (dim + `setInterceptsMouseClicks(false,false)`) on Matrix-6/6R, with Matrix-1000-only footer published/cleared on gray enter/leave (not on click).

## Deferred from: code review of 5-1-clipboardservice-compatibility-matrix (2026-06-18)

- **`pasteModule` returns true when all params skipped** — implicit UX per spec; no partial-paste feedback in v1; revisit if Story 7.2 needs paste-outcome granularity.
- **Cross-module paste uses `displayName` matching** — same pattern as Epic 3 init services; relies on PluginDisplayNames SSOT invariant.
- **No thread-safety contract on ClipboardService** — message-thread assumption aligned with other Core services until Story 7.2 wiring.
- **`ClipboardService.cpp` exceeds 200-line self-review target** — 467 lines with anonymous-namespace helpers; optional split if file grows in 7.2.

## Deferred from: code review of 3-4-master-module-init-confirmation-path (2026-06-18)

- **Flag suppress sans RAII** (`PluginProcessor.cpp:1347-1349`) — même set/restore que story 3.3 ; ScopeGuard si refactor transversal.
- **Init re-déclenché au chargement preset** — propriétés `midiInit`/`vibratoInit`/`miscInit` (timestamps) sérialisées dans `copyState` ; pattern identique Matrix Mod init 3.3.
- **Pas de tests GUI Cancel/Confirm** — FR-17 couvert manuellement (SM-1) ; pas de harness GUI automatisé v1.
- **`handleMasterModuleInitPropertyChange` > 15 lignes** — hygiène Clean Code, non bloquant AC.
- **`kMatrix1000OnlyFooterMessage` dans le même diff** — hunk story 8.5 ; découper au commit.

## Deferred from: code review of 3-3-matrix-mod-init-defaults (2026-06-17)

- **Suppress flag without RAII** (`PluginProcessor.cpp:1286-1293`) — Same set/restore pattern as `swapMatrixModBusContents`; cross-cutting hygiene if scope guard is introduced later.
- **Hardcoded if-chain `parseMatrixModBusInitIndex`** — Mirrors `parseBankButtonIndex`; safe while `kModulationBusCount == 10`; revisit if bus count becomes variant-specific.
- **`sendProgramChange` in `handlePatchNumberChange`** — Bundled from patch-manager / 8-5 work in the same `PluginProcessor` diff, not 3-3 AC scope.
- **`"deviceDetected"` string literal** — Bundled device-type reconciliation; name constant when 8-5 / device work is finalized.

## Deferred from: code review of u-11-module-panel-config-dedup (2026-06-17)

- **O(n) linear descriptor scan at panel construction** (`PluginHelpers.cpp:63-124`) — factory hash maps exist but builder uses PluginHelpers scan; negligible at 13-panel init unless resolution path (A) adopted.
- **`PluginHelpers::resolveParameterWidgetKind` exceeds Clean Code limits** (`PluginHelpers.cpp:63-124`) — ~60 lines, high cyclomatic complexity; accepted per code-review decision B (2026-06-17); optional future hygiene refactor.

## Deferred from: code review of u-2b-d-013-paint-hairlines (2026-06-17)

- **`MultiColumnPopupMenu` manual border calc** (`MultiColumnPopupMenu.cpp`) — bypasses `snappedStrokeThicknessFromDesign`; out of U-2b AC 2 scope.
- **ScrollablePopupMenu thumb inset baked at ctor** (`ScrollablePopupMenu.cpp:259-263`) — `logicalInsetPixelsFromDesign` uses `displayScale` 1.0 before component is on-screen; needs CustomScrollBar refresh API; cosmetic Retina thumb inset.
- **EnvelopeDisplay / TrackGeneratorDisplay zero-bounds mid-drag** — division-by-zero risk if host resizes during gesture; pre-existing, not introduced by hairline migration.
- **SectionHeader contentArea height vs component height at high uiScale** — pre-existing layout scaling (U-2), not paint hairline scope.
- **`systemDisplayScaleForComponent` in paint() per frame** — established pattern across compliant widgets; perf optimization deferred.

## Deferred from: code review of u-1-testcomponent-enrichment-d-064 (2026-06-16) — Group 1 Infrastructure

- **CMake `TIMESTAMP` build date frozen at configure time** (`CMakeLists.txt`) — bundled versioning change, not U-1 scope.
- **`MATRIX_CONTROL_PRERELEASE_SUFFIX` defaults to `"alpha"`** (`CMakeLists.txt`) — release-build footgun from bundled CMake changes.
- **`juce_gui_basics` added to unit test target** (`CMakeLists.txt`) — headless CI risk; unrelated to TestComponent sandbox.
- **`restoreSettingsPanelFromState` skips HW latency in standalone** (`PluginEditor.cpp`) — settings consolidation story scope.
- **`refreshAudioFromCombo` fallback without populated header** (`PluginEditor.cpp`) — header-panel story scope.
- **VST3 helper `-Wno-deprecated-declarations` removal** (`CMakeLists.txt`) — unrelated build hygiene.
- **`juce_gui_extra` linked without documented rationale** (`CMakeLists.txt`) — About/popup story scope.
- **`std::function` heap alloc on every `layoutTestContentHost` pass** (`TestComponent.cpp`) — perf optimization, not blocking UAT.

## Deferred from: code review of 7-10-about-modal (2026-06-16)

- **Unrelated `ModulePanelConfigBuilder` changes bundled in same commit range** (`CMakeLists.txt`) — separate story `u-11-module-panel-config-dedup`; split for cleaner review boundaries.
- **No automated About UI tests** (Escape, click-outside, menu wiring) — AC8 accepts manual link verification for v1.
- **Build clean claim not evidenced in diff** (AC7) — verify at merge/CI.
- **Fixed `kDesignHeight` may clip if fonts or localized strings grow** (`AboutPanel.h`) — English-only v1 per story out-of-scope.
- **`baseWidth <= 0` scale fallback skips `updateAboutWindowLayout`** (`PluginEditor.cpp`) — same pattern as Settings window.

## Deferred from: code review of u-0b-factory-dimension-registry-and-descriptor-decoupling (2026-06-09)

- **`patchMutatorEnable*` descriptor type vs registry width** — Descriptors typed `kButton`, UI uses `TSS::Toggle`; registry returns `kInit` for guard only. Proper fix: add `kToggle` descriptor type (future taxonomy story).
- **`WidgetFactory` default slider overload still reads `Design*`** (`WidgetFactory.cpp:63-64`) — AC 2.1 permits unchanged overload; slider dimension registry migration deferred.
- **Dual Design* read paths (DimensionFactory + WidgetDimensionRegistry)** — Path A architecture; registry reads `DesignAtoms` by design; runtime struct unification deferred.
- **Suffix/prefix registry rules fragile** (`WidgetDimensionRegistry.cpp`) — accepted Path A trade-off; explicit map expansion when ID taxonomy changes.
- **No `DimensionFactory` unit tests** — AC 7 requires registry guard only; dimension struct coherence tests deferred.

## Deferred from: code review of 2-10-matrix-mod-bus-reorder-sysex (2026-06-06)

- **`suppressMatrixModParameterSysEx_` bool vs nested counter** (`PluginProcessor.h:185`) — story spec recommends bool; nested multi-swap reentrancy out of scope for message-thread v1.

## Deferred from: code review of r-3-midi-port-open-error-feedback (2026-06-06)

- **`MidiPortOpenResult` types colocated in `MidiPortOpenFeedback.h`** — pulls `juce_audio_processors` into port headers; extract to `MidiPortOpenResult.h` if port layer grows.
- **No end-to-end `kOpenRejected` propagation test** — formatter branch covered; OS-level open rejection not mockable without harness.

## Deferred from: code review of r-2-hardware-latency-gui (2026-06-06)

- **Standalone header layout overlap (HW LATENCY + SCALE/SKIN vs UI ELEMENTS)** (`HeaderPanel.cpp`) — superseded by planned SETTINGS window story (Epic 7.7+); header interim layout accepted until then.
- **Redundant `setHardwareLatencyMs` + `updateHostDisplay` on editor open** (`PluginEditor.cpp:130-132`) — idempotent host refresh; no functional bug.
- **Sample-rate fallback 44100 before first `prepareToPlay`** (`PluginProcessor.cpp:512-518`) — corrected on prepare; same pattern as audio passthrough.
- **No automated APVTS round-trip test for `hardwareLatencyMs`** — mirrors existing `inputGainDb` test gap.

## Deferred from: code review of 2-11-header-panel-layout-and-widget-styling (2026-06-05)

- **Slider `-inf` display keyed on `unit_ == "dB"`** (`Slider.cpp:127`) — only header gain slider uses dB unit today; flag or per-slider opt-in when a second dB slider is added.
- **Optional `MidiManager::dispatchOutboundMessage` outbound-notify test** (`MidiManagerTests.cpp`) — AC 7.2 optional; producer + `MidiActivityTrackerTests` cover main paths.
- **Clock step-back guard in `computeLevelFromTimestamp`** (`MidiActivityTracker.cpp:11`) — inherited from Story 2.8; extremely rare on monotonic hi-res counter.

## Deferred from: code review of 2-8-activity-leds-on-queue-traffic (2026-06-05)

- **`memory_order_relaxed` on activity atomics** — matches `AudioPassthroughProcessor` peak pattern (Story 2.7); acquire/release optional hardening deferred.
- **`ActivityLed` unused `width_`/`height_`/`uiScale_`** — mirrors `PeakIndicator` prior art; cleanup deferred to Story 7.8 header polish.
- **No unit test for `MidiManager::dispatchOutboundMessage` tracker notify** — optional coverage; producer + EditorPath tests cover main paths.
- **Clock step-backward guard in `computeLevelFromTimestamp`** — extremely rare on monotonic hi-res counter; low priority.

## Deferred from: code review of 2-7-audio-passthrough-and-peak-indicator (2026-06-05)

- **Standalone audio-from combo not refreshed on device change** (`PluginEditor.cpp:73-77`) — follow-up UX; spec lists channels at editor open only.
- **Weak symbols (`__attribute__((weak))`) not portable to MSVC** (`StandaloneAudioInputRouterStubs.cpp:5-15`) — Windows build follow-up; macOS verified.
- **Standalone `audioFromSourceId` uses unstable numeric channel indices** (`StandaloneAudioInputRouterStandalone.cpp:35-36`) — device-change edge case; channel names as IDs optional hardening.
- **`getInstrumentPathEnabled` reads `apvts.state` on audio thread (standalone)** (`PluginProcessor.cpp:321-324`) — pre-existing pattern extracted from `processBlock`; atomic cache deferred to Epic 7/8.
- **Redundant `setAudioFromSourceId` / `setInputGainDb` on startup** (`PluginProcessor.cpp:386-388`, `PluginEditor.cpp:97-112`) — harmless duplication between ctor init and editor restore.

## Deferred from: code review of 2-9b-header-routing-controls-uat-slice (2026-06-05)

- **~~Combo/backend mismatch si `MidiManager::set*Port` échoue~~** (`PluginProcessor.cpp`) — ~~pattern brownfield pre-existing ; combo avance, APVTS inchangé jusqu’au prochain succès.~~ **Resolved 2026-07-25 (v1-2, review patch option 2)**: reporting sync / standalone / last deferred attempt align APVTS to open reality; soft intermediate plugin retries keep the desired id for reopen; Header combo resyncs from APVTS.
- **Double forwarding host buffer en standalone** (`PluginProcessor.cpp:210-218`) — AC #7 assume buffer hôte vide ; edge case host injectant MIDI en standalone.
- **~~MIDI FROM + KEYBOARD FROM même device~~** (`HeaderPanel` / `PluginProcessor`) — ~~deux `juce::MidiInput` sur un identifiant ; pas de garde UI dans scope UAT slice.~~ **Resolved 2026-07-25 (v1-2, review patch)**: standalone rejects same-id on interactive setters **and** on `syncMidiPortsFromStateImpl`; conflict footer clears after a successful distinct selection.
- **`setStateInformation` sans resync ports/combos** (`PluginProcessor.cpp:233-246`) — restore ports uniquement au ctor `PluginEditor` ; reload session complète OK. (Full host reload resync remains out of v1-2 scope beyond open/combo coherence.)
- **Thread safety `keyboardFromEnabled` message/audio** (`PluginProcessor.cpp:213-214`) — `juce::var` lu audio thread, écrit message thread ; pre-existing story 2.3.

## Deferred from: code review of 2-9-wire-midimanager-queue-consumer (2026-06-05)

- **RPC + consumer concurrent `sysExDelay_` / `MidiSender` access** (`MidiManager.cpp:223,275,351`) — brownfield threading; story completion notes accept timestamp-only gate; `MidiSender` not thread-safe if inquiry runs concurrent with consumer; no call-site refactor in scope.
- **AC #8c strict `millisUntilNextAllowed` assertion absent** (`MidiManagerTests.cpp:113-133`) — gate-sharing test verifies drain-without-hang only; strict timing deferred to `SysExInterMessageDelayTests` per dev notes.
- **`stopThread` during blocking `waitUntilReady`** (`MidiManager.cpp:351`) — consumer may block on inter-SysEx sleep; teardown races possible; same pattern as existing `PluginProcessor` lifecycle.
- **No test for `MidiConnectionException` → `updateErrorState` in consumer** (`MidiManagerTests.cpp`) — catch branch unverified; no-output guard prevents throw in current tests.
- **Drain tests assert queue empty, not bytes on wire** (`MidiManagerTests.cpp`) — no spy on `sendMidiMessage`/`sendSysEx`; hardware validation deferred to Story 2.9b smoke.

## Deferred from: code review of 2-6-matrix-mod-bus-parameter-sysex (2026-06-05)

- **`readPackedByte` silent zero on invalid offset** (`MatrixModBusParameterSysExDispatcher.cpp:44-47`) — same `PackedFieldCodec::safeOffset` pattern as `PatchParameterSysExDispatcher`; descriptor offsets are stable.
- **`syncIntToBuffer` / `syncChoiceToBuffer` skip when `rawValue == nullptr`** (`ApvtsPatchMapper.cpp:38-47`) — pre-existing mapper behaviour; Matrix Mod extension inherits it.
- **Unknown `parameterId` silent return** (`MatrixModBusParameterSysExDispatcher.cpp:25-27`) — matches patch dispatcher; typo in ID fails silently in release.
- **Dual routing ID sets** (`PluginProcessor.cpp:632-643`) — `patchParameterIds_`, `matrixModParameterIds_`, and dispatcher map built separately; established 2.4/2.5 branching pattern.
- **Matrix Mod mapper test one-way only** (`ApvtsPatchMapperTests.cpp:175-211`) — `apvtsToBuffer` spot-check bus 0 satisfies story task; full `bufferToApvts` round-trip optional.
- **No SysEx coalescing on rapid Matrix Mod edits** (`PluginProcessor.cpp:518-525`) — one 0x0B per property change by design (FR-14); debounce deferred to future perf work.

## Deferred from: code review of 2-5-apvts-master-parameter-to-full-master-sysex-0x03 (2026-06-05)

- **Choice unit test omits full payload byte-compare** (`MasterParameterSysExDispatcherTests.cpp:91-123`) — int test compares `msg->sysExData == expected`; choice test stops at header/frame checks. AC #5 satisfied; parity optional.
- **Full test-suite pass not evidenced in changeset** — no CI log or local `Matrix-Control_Tests` output in artifact; run before merge.

## Deferred from: code review of 2-4-apvts-patch-parameter-to-sysex-0x06 (2026-06-04)

- **`MidiManager::enqueueRemoteParameterEdit` sans tests** (`MidiManager.cpp:172`) — garde silencieuse + enqueue EditorPath ; `MidiManagerTests` reste stub TODO, hors périmètre 2.4.
- **Pas de test E2E `PluginProcessor` → `MidiManager` → queue** — câblage prod validé par revue ; test d’intégration reporté à story consommateur / harness MIDI.
- **`apvtsToBuffer()` O(n) par changement patch** (`PluginProcessor.cpp:501`) — aligné dev notes 2.4 ; batching perf = story future.

## Deferred from: code review of 2-2-sysexdelayprofile-and-inter-message-delay (2026-06-04)

- **Inquiry / RPC SysEx bypass inter-SysEx gate** (`MidiManager.cpp:204,252`) — only `sendSysExWithDelay` uses `SysExInterMessageDelay` per AC #5; global gate for all outbound SysEx deferred to Story 2.9 consumer.
- **4-char Device Inquiry version limits optimised EPROM detection** (`SysExDecoder.cpp:181-191`) — `extractDeviceVersion` fills at most 4 chars; full `TAUNTEK`/`GLIGLI`/`NORDCORE` tokens cannot match on real replies until decoder/SM-1 extends version extraction.

## Deferred from: code review of 2-1-midioutboundqueue-core (2026-06-04)

- **Unbounded queue growth** (`MidiOutboundQueue.cpp:5`) — no max depth; revisit with 2.9 consumer or flood policy.
- **SysEx via `enqueueRealtime`** (`MidiOutboundQueue.cpp:5`) — no `isSysEx()` reroute; producer discipline in 2.3.
- **`isEmpty` / `dequeue` TOCTOU** (`MidiOutboundQueue.cpp:38`) — consumer must not gate on prior `isEmpty()`.
- **Large SysEx copy + mutex hold on dequeue** (`MidiOutboundQueue.cpp:30`) — audio enqueue can block; profile before optimizing.
- **No flush/clear API** (`MidiOutboundQueue.h`) — disconnect/panic handling deferred to 2.9.
- **`enqueueRealtime` by-value copy** (`MidiOutboundQueue.cpp:5`) — optional `&&` overload if profiling warrants.
- **Empty SysEx `MemoryBlock` accepted** (`MidiOutboundQueue.cpp:11`) — validate at consumer if needed.
- **Single-consumer not enforced** (`MidiOutboundQueue.cpp:17`) — document for `MidiManager::run()` in 2.9.
- **Tests beyond AC A–D** (`MidiOutboundQueueTests.cpp:10`) — SysEx byte assert, concurrency optional later.

## Deferred from: code review of 1-5-patch-name-bytes-0-7-sync (2026-06-04)

- **`apvtsToBuffer` no thread contract, allocates** (`PatchNameSyncer.cpp:15`) — `valueTreePropertyChanged` may fire off the message thread; `getProperty().toString()` + `setName` allocate. Same pre-existing pattern as `ApvtsPatchMapper`; revisit with threading-hardening story.
- **Lossy 6-bit/7-bit charset round-trip in `PatchModel`** (`PatchModel.cpp:62`) — `setName` masks 0x7F, `getName` masks 0x3F + remaps codes < 0x20; identity only in printable 0x20-0x5F band. Pre-existing `PatchModel` behavior, out of Story 1.5 scope.
- **Model name not seeded from default at startup** (`PluginProcessor.cpp:271`) — default `"--------"` set before `addListener`, so `apvtsToBuffer` never runs at construction; model name stays zero-init (decodes `"@@@@@@@@"`) until first edit/patch load. Matches existing mapper construction pattern.

## Deferred from: code review of 1-3-apvtspatchmapper-round-trip (2026-06-04)

- **`apvtsToBuffer()` O(n) full-buffer syncs per parameter change** (`PluginProcessor.cpp:459`) — intentional for Story 1.3; batching belongs in a future performance story.
- **Silent null skip without assertion** (`ApvtsPatchMapper.cpp:36-38`) — correct guard for synthetic-descriptor test pattern; add `jassert` if stricter contract needed.
- **Thread safety — `bufferToApvts()` / `apvtsToBuffer()` unguarded** (`ApvtsPatchMapper.cpp`) — explicitly scoped to future threading hardening story per spec dev notes.
- **`memset` in Test C bypasses `PatchModel` API** (`ApvtsPatchMapperTests.cpp:190`) — acceptable direct-buffer reset in test; revisit if PatchModel gains write invariants.
- **Descriptor vectors built twice at startup** (`PluginProcessor.cpp:526-534`) — mapper ctor + `buildPatchParameterIdSet()` both call static builders; startup-only, negligible cost.
- **Hardcoded `intDescs[0]` / `[2]` indices in tests** (`ApvtsPatchMapperTests.cpp:132-134`) — confirmed correct by ECH reading `PluginDescriptorsPatchEdit.cpp`; same deferred pattern as Story 1.4.
- **Public `bufferToApvts()` feedback loop risk** (`ApvtsPatchMapper.h:22`) — not called in current code; Story 2.4 caller sites must use `MessageManager::callAsync` per spec thread note.

## Deferred from: code review of 1-4-apvtsmastermapper-round-trip (2026-06-04)

- **Hardcoded vector indices in tests** (`Tests/Unit/ApvtsMasterMapperTests.cpp:130`) — `intDescs[0]` / `intDescs[2]` rely on `buildIntDescriptors()` returning a stable order; tests pass and document expected index-to-parameter mapping; revisit with `std::find_if` if descriptor order ever changes.

## Deferred from: code review of 1-2-mastermodel-packed-buffer (2026-06-03)

- **`safeOffset` no release-mode bounds guard** (`Source/Core/Models/PackedFieldCodec.cpp:22`) — debug-only jassert mirrors the original PatchModel pattern; descriptor offsets are compile-time constants so the risk is low; revisit if runtime-provided offsets are ever introduced.
- **`choices.size() - 1` size_t underflow when choices is empty** (`Source/Core/Models/MasterModel.cpp:30`, same in `PatchModel.cpp`) — pre-existing from Story 1.1; all real descriptors have ≥ 1 choice; add `jassert(!descriptor.choices.isEmpty())` if stricter contract is desired.

## Deferred from: code review of 1-1-patchmodel-packed-buffer (2026-06-02)

- **`signBitPosition` undefined for `maxValue ≤ 0` or non-`2^n−1` ranges** (`Source/Core/Models/PatchModel.cpp:53-58`) — `jlimit` acts as a safety net so no current descriptor is affected; revisit if a signed descriptor with a non-power-of-two max is ever added.
- **`getChoiceIndex` silently clamps stale/corrupt buffer bytes** (`Source/Core/Models/PatchModel.cpp:40`) — defensive clamping via `jmax`/`jlimit` is correct for the current descriptor set; add `jassert(!descriptor.choices.isEmpty())` if a stricter contract is desired.

## Deferred from: code review of 6-5-retry-from-parent-snapshot (2026-06-20)

- **Footer messages not asserted in retry tests** (`PatchMutatorEngineTests.cpp`) — AC2 requires `{ success: false, footerMessage }`; constants exist and are returned but tests only check `success`.
- **`retry_usesParentSnapshot_notResult` does not prove algorithm input source** (`PatchMutatorEngineTests.cpp:354-356`) — asserts stored `parentSnapshot` byte, not that `working` was loaded from `parentSnapshot` vs `result`.
- **Missing-root failure path untested** (`PatchMutatorEngine.cpp:165-170`) — stale `selectedRootIndex_` with no matching root returns `kNoSelectionFooterMessage`; no test.
- **Highest-sorted-root fallback untested** (`PatchMutatorEngine.cpp:369-373`) — no retry test with multiple roots and `selectedRootIndex_ < 0`.
- **`retry_noOpRecipe_blocked` covers Amount=0 only** (`PatchMutatorEngineTests.cpp:441`) — `randomPercent == 0` guard path unverified.

## Deferred from: code review of 7-3c-bank-utility-unlock-simplify (2026-06-19)

- **Point rouge transitoire « off » lors d'une sélection de banque** (`InternalPatchesPanel.cpp:76-88`) — `kCurrentBankNumber` déclenche `refreshBankLockIndicator` avant `markBanksLockedInApvts()` ; état final correct ; risque visuel faible.
- **Nom `kBanksLocked` ne reflète plus la sémantique display-only** — dette sémantique pré-existante ; rename hors scope 7-3c.
- **Commande grep AC#9 dans la story** — chemin répertoire inexistant ; cosmétique doc.
- **`InternalPatchesPanel.cpp/.h` absents du File List story** — wiring indicateur AC#7 ; mettre à jour le File List.

## Deferred from: spec-mutator-synth-load-history-export-compare (2026-07-16)

- source_spec: `_bmad-output/implementation-artifacts/spec-mutator-synth-load-history-export-compare.md`
  summary: History-gate and collision AlertWindow modals run nested message loops from APVTS/ValueTree change paths.
  evidence: Blind Hunter; `handlePatchNumberChange` → `confirmPatchContextChangeGate` → `runModalLoop`; re-entrancy risk if timers/edits fire during modal. Partial mitigation (2026-07-16 review): gate refuses off message-thread; nested-loop redesign still open.

- source_spec: `_bmad-output/implementation-artifacts/spec-mutator-synth-load-history-export-compare.md`
  summary: ~~Hard-coded 50 ms settle / 500 ms queue-idle timeouts for device dump may be wrong for slow MIDI interfaces.~~ **Resolved 2026-07-25 (v1-2)**: `MidiRequestTiming` SSOT with profile-aware floors shared by dump + inquiry; idle timeout still fails dump (v1-1 path).
  evidence: Blind Hunter / Edge Case; silent stale-buffer risk if synth is slower than settle; needs hardware profiling or delay profile hook.

- source_spec: `_bmad-output/implementation-artifacts/spec-mutator-synth-load-history-export-compare.md`
  summary: Compare footer clear matches exact `kCompareLockedFooter` string only.
  evidence: Blind Hunter; brittle if another message overwrites the footer while Compare is active.

- source_spec: `_bmad-output/implementation-artifacts/spec-mutator-synth-load-history-export-compare.md`
  summary: End-to-end device-dump path has no mocked-MIDI unit coverage.
  evidence: Blind Hunter + Completion Notes; only idle/availability smoke tests exist; needs fake MIDI port harness.

- source_spec: `_bmad-output/implementation-artifacts/spec-mutator-synth-load-history-export-compare.md`
  summary: History-gate Export path and Export button path handle collision resolution via two different sync/async styles.
  evidence: Blind Hunter; gate captures sync resolution; button uses async callback — latent fork if modal becomes async.

- source_spec: `_bmad-output/implementation-artifacts/spec-mutator-synth-load-history-export-compare.md`
  summary: Export Keep-both collision suffixes stop at `-999` and may return an existing folder.
  evidence: Code review 6-13; `resolveKeepSessionFolder` max suffix 999; extreme-stress only — harden with explicit failure or unbounded suffix later.

## Deferred from: spec-disabled-controls-look (2026-07-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-disabled-controls-look.md`
  summary: Dead `*BorderDisabled` Look/skin fields remain loaded while paint uses enabled border colours.
  evidence: Blind Hunter / Edge Case; Button, Toggle, ButtonLike tokens still wired but unused at paint time — cleanup when skin API is next trimmed.

- source_spec: `_bmad-output/implementation-artifacts/spec-disabled-controls-look.md`
  summary: Very small or near-zero slider values can omit the disabled value fill (width rounds to 0).
  evidence: Edge Case Hunter; same rounding path as enabled sliders; pre-existing, not introduced by the three-layer disabled paint.

## Resolved during code review 6-13 (2026-07-16)

- Device dump no longer blocks the message thread (`requestSinglePatchAsync` + timers).
- Dump failure / no device keeps Mutator history (clear only after successful dump).
- Async one-shot SysEx capture ignores non-patch frames and keeps listening until timeout.
- History-gate modal refused when not on the message thread (`jassert` + cancel).


## Deferred from: spec-startup-patch-name-default (2026-07-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-startup-patch-name-default.md`
  summary: No PluginProcessor-level unit test asserts PatchNameSyncer model bytes after session restore.
  evidence: Blind Hunter; MutatorRecipePersistenceTests cover APVTS helpers only — model sync lives in PluginProcessor::resetEphemeralMutatorStateAfterSessionLoad.

- source_spec: `_bmad-output/implementation-artifacts/spec-startup-patch-name-default.md`
  summary: Patch-name session policy lives inside MutatorSessionPersistence helpers.
  evidence: Blind Hunter; kPatchName is Patch Edit metadata, not mutator-scoped — risk if mutator-only persistence is later refactored without noticing the name rule.

- source_spec: `_bmad-output/implementation-artifacts/spec-startup-patch-name-default.md`
  summary: Offline (no MIDI ports) session restore can keep patch PARAM values while Patch Name resets to --------.
  evidence: Blind Hunter; accepted for this bugfix per D-010 / option 1; PARAM strip policy remains SessionPersistencePolicy scope.

## Deferred from: quick-dev midi-docs-oberheim-verification (2026-07-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-midi-docs-oberheim-verification.md`
  summary: Matrix-1000 Global Parameter table omits byte 33 (jumps 32→34) as in the official manual.
  evidence: Blind Hunter; PDF table has the same gap; do not invent a Not Used row without a clearer source.

- source_spec: `_bmad-output/implementation-artifacts/spec-midi-docs-oberheim-verification.md`
  summary: Matrix-1000 Bank Select SysEx reconstruction not glyph-proven from the scanned PDF OCR.
  evidence: Blind Hunter; page OCR is mangled; MD form retained pending a cleaner scan or hardware capture.

- source_spec: `_bmad-output/implementation-artifacts/spec-midi-docs-oberheim-verification.md`
  summary: Matrix-6/6R remote-edit prose references a Select Parameter operation with no opcode section.
  evidence: Blind Hunter; youngmonkey page also lacks that opcode; source gap, not introduced by this verification.


## Deferred from: code review of 8-1-devicetyperegistry-and-member-byte-fix (2026-07-17)

- source_spec: `_bmad-output/implementation-artifacts/8-1-devicetyperegistry-and-member-byte-fix.md`
  summary: Member-byte accept/reject decision tree remains duplicated across DeviceTypeRegistry, SysExDecoder::validateMatrixFamilyDevice, and SysExDelayProfile::deviceFamilyFromMemberBytes.
  evidence: Blind Hunter; constants are shared but branching is not — future UAT byte changes risk partial updates.

- source_spec: `_bmad-output/implementation-artifacts/8-1-devicetyperegistry-and-member-byte-fix.md`
  summary: SysExDelayProfileTests hardcode 0x02/0x00 and 0x01/0x00 instead of SysExConstants::DeviceInquiry named constants.
  evidence: Blind Hunter; pre-existing test style; unknown-member fallback can mask constant drift.

- source_spec: `_bmad-output/implementation-artifacts/8-1-devicetyperegistry-and-member-byte-fix.md`
  summary: Asymmetric naming kExpectedFamily (low only) vs kExpectedFamilyHigh invites incomplete family checks.
  evidence: Blind Hunter; rename would touch call sites beyond this story’s audit scope.

- source_spec: `_bmad-output/implementation-artifacts/8-1-devicetyperegistry-and-member-byte-fix.md`
  summary: Optional decoder golden coverage only rejects bad familyHigh; missing wrong manufacturer / familyLow / swapped D-080 members / happy-path familyHigh asserts.
  evidence: Blind Hunter; AC6 treats golden decoder tests as optional.

- source_spec: `_bmad-output/implementation-artifacts/8-1-devicetyperegistry-and-member-byte-fix.md`
  summary: testD080MemberConstants does not lock provisional kMatrix6MemberLow/High against named literals.
  evidence: Blind Hunter; AC2 only requires M-1000 D-080 lock.

- source_spec: `_bmad-output/implementation-artifacts/8-1-devicetyperegistry-and-member-byte-fix.md`
  summary: fromApvtsProperty remains untested in DeviceTypeRegistryTests.
  evidence: Blind Hunter; AC6 focuses on inquiry / member-byte mapping, not APVTS override path.

## Deferred from: code review of 8-2-device-inquiry-and-footer-identity (2026-07-18)

- source_spec: `_bmad-output/implementation-artifacts/8-2-device-inquiry-and-footer-identity.md`
  summary: ~~Timer::callAfterDelay / MessageManager::callAsync lambdas capture raw MidiManager `this` without SafePointer; destructor bumps async token but cannot stop a callback that already started on a destroyed object.~~ **Resolved 2026-07-25 (v1-3)**: `JUCE_DECLARE_WEAK_REFERENCEABLE(MidiManager)` + WeakReference guards on Device Inquiry and `requestSinglePatchAsync` deferred closures; `asyncRequestToken_` retained for living-object cancel.
  evidence: Blind Hunter + Edge Case Hunter; same pattern already used by requestSinglePatchAsync / armAsyncSinglePatchCapture.

- source_spec: `_bmad-output/implementation-artifacts/8-2-device-inquiry-and-footer-identity.md`
  summary: No jassert that performDeviceInquiry runs on the message thread (Timer / callAsync assumptions).
  evidence: Edge Case Hunter; today only syncMidiPortsFromStateImpl (message thread) calls refresh → inquiry.

- source_spec: `_bmad-output/implementation-artifacts/8-2-device-inquiry-and-footer-identity.md`
  summary: No unit tests for async Device Inquiry success, timeout, invalid re-arm, or cancel/restart under a fake receiver — only DeviceInquiryTrigger debounce + clear-when-no-ports.
  evidence: Blind Hunter; story T5 allows documenting manual UAT when no injectable seam exists.

## Deferred from: code review of t-1-matrix-device-inquiry-simulator (2026-07-18)

- source_spec: `_bmad-output/implementation-artifacts/t-1-matrix-device-inquiry-simulator.md`
  summary: No automated tests in Matrix-Simulator repo after extract; goldens live only in Matrix-Control SysExEncoderTests and cannot catch simulator DeviceInquiry.h drift.
  evidence: Blind Hunter; Acceptance Auditor soft drift-process note.

- source_spec: `_bmad-output/implementation-artifacts/t-1-matrix-device-inquiry-simulator.md`
  summary: Matrix-Simulator CMakeLists hard-codes machine-local JUCE absolute paths (plus env/preset fallbacks).
  evidence: Blind Hunter; same developer-machine pattern as Matrix-Control.

- source_spec: `_bmad-output/implementation-artifacts/t-1-matrix-device-inquiry-simulator.md`
  summary: Once hasPortFilter_ is true, enabled port IDs are sticky — stale identifiers accumulate and there is no UI path back to “all ports”.
  evidence: Blind Hunter + Edge Case Hunter (empty filter / persistence).

- source_spec: `_bmad-output/implementation-artifacts/t-1-matrix-device-inquiry-simulator.md`
  summary: Non-inquiry SysEx floods post unbounded MessageManager::callAsync log lines with no rate limit.
  evidence: Edge Case Hunter; AC only requires ignore/log without crash.

## Deferred from: code review of 8-3-ui-lock-without-synth (2026-07-18)

- source_spec: `_bmad-output/implementation-artifacts/8-3-ui-lock-without-synth.md`
  summary: Four CompareLockBinder instances each call syncDeviceLockFooter from apply — no single owner for left-zone device-lock guidance.
  evidence: Blind Hunter; BodyPanel, SharedPanel, PatchManagerPanel×2.

- source_spec: `_bmad-output/implementation-artifacts/8-3-ui-lock-without-synth.md`
  summary: maySendEditorSysEx / isDeviceInquirySysEx allowlist is unit-tested but MidiManager inquiry bypasses via ungated sendSysExWithDelay; gate API is deviceDetected-only.
  evidence: Blind Hunter; intentional path-based unlock today — wire or document later.

## Deferred from: quick-dev review of spec-8-4-virtual-instrument-registration-and-bus-layout (2026-07-19)

- source_spec: `_bmad-output/implementation-artifacts/spec-8-4-virtual-instrument-registration-and-bus-layout.md`
  summary: ~~Master SysEx fail-closed is not centralized in MidiManager::sendMaster — only PluginProcessor dispatch and ModuleActionHandler INIT are gated.~~ **Resolved 2026-07-25 (v1-3)**: centralized fail-closed in `MidiManager::sendMaster` (upstream gates retained).
  evidence: Blind Hunter; future callers of MasterParameterSysExDispatcher could bypass FR-46.

- source_spec: `_bmad-output/implementation-artifacts/spec-8-4-virtual-instrument-registration-and-bus-layout.md`
  summary: ~~When master edit becomes allowed after detection, stored master APVTS is not flushed to hardware until the next parameter edit.~~ **Resolved-by-doc 2026-07-25 (v1-3)**: product rule is **next edit only** — no auto-flush of MASTER APVTS on unlock (explicit V1.3 AC5; not open feature debt unless reopened).
  evidence: Edge Case Hunter; no AC requires auto-sync on unlock for MASTER.

## Deferred from: code review of v1-3-release-hygiene-and-hardening (2026-07-25)

- Hygiene pytest fixtures only synthesize Linux VST3/Standalone trees; macOS `.app`/`.component` and Windows `.exe` layouts from `discover_artefact_paths` are untested in `test_check_release_hygiene.py` (scan logic still covered; Release matrix legs exercise real layouts).
- `processOutboundQueue` still admits SysEx via `maySendEditorSysEx` only — no FR-46/`isMasterEditAllowed` re-check. A MASTER blob already on the queue (TOCTOU on device type, or a future enqueue site) can still ship on Matrix-6/6R. V1.3 AC4 scoped fail-closed at `sendMaster` only.

## Deferred from: code review of 10-3-trackgeneratordisplay-direct-apvts-editing (2026-07-20)

- source_spec: `_bmad-output/implementation-artifacts/10-3-trackgeneratordisplay-direct-apvts-editing.md`
  summary: After endChangeGesture clears the gesture gate, a callAsync lambda queued before the drag can still apply a pre-drag value to the display (gate only skips while the gesture is active). Same pattern as EnvelopeDisplayApvtsBinding; fix would need a generation/token across envelope + track bindings.
  evidence: Blind Hunter; intentional copy of 10.2 gesture-gate pattern.

## Deferred from: code review of u-9-master-edit-panel-layout-audit.md (2026-07-24)

- source_spec: `_bmad-output/implementation-artifacts/u-9-master-edit-panel-layout-audit.md`
  summary: At odd UI Scale presets, the sum of individually scaled Master Edit strips (header + modules + gaps) can leave unused bottom slack or starve later strips; story policy is fixed scaled strips with aggregate residual UAT on U-10. **U-10 accepted delta (2026-07-24).**
  evidence: Blind Hunter + Edge Case Hunter; MasterEditPanel.cpp resized.

- source_spec: `_bmad-output/implementation-artifacts/u-9-master-edit-panel-layout-audit.md`
  summary: Parent-assigned module heights (scaledInt of whole-module design heights) can disagree by a pixel with BaseModulePanel’s interior sum (scaled header + N × scaled row) at non-100% presets — possible internal clipping/slack inside Midi/Vibrato/Misc. **U-10 accepted delta (2026-07-24).**
  evidence: Blind Hunter; no module code changed in U-9; U-10 residual.

- source_spec: `_bmad-output/implementation-artifacts/u-9-master-edit-panel-layout-audit.md`
  summary: MasterEditPanelDimensions::sectionHeaderWidth is injected and used at construction, but resized() sizes the section header from the full parent strip width — latent coupling if header width ever diverges from panel width. **U-10 accepted delta (2026-07-24) — latent, not UAT-blocking.**
  evidence: Blind Hunter; pre-existing, unchanged by U-9 stack refactor.

## Deferred from: code review of spec-standalone-audio-input-passthrough (2026-07-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-audio-input-passthrough.md`
  summary: Stereo source ids carry a start index (`stereo:N`) but AudioPassthroughProcessor stereo mode always reads bus channels 0/1 — selecting a second stereo pair on >2 active inputs is cosmetic only.
  evidence: Blind Hunter; pre-existing routing limit; JUCE settings typically max two active inputs so rarely reachable.

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-audio-input-passthrough.md`
  summary: Compacted `mono:N` / `stereo:N` ids are stable only for a given active-channel bitmask — enabling a different subset can make the same string refer to a different physical input.
  evidence: Blind Hunter; related to deferred Story 2.7 unstable numeric channel indices; hardware-name ids would be a larger hardening.

## Deferred from: quick-dev spec-logo-alt-click-audio-midi (2026-07-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-logo-alt-click-audio-midi.md`
  summary: Shift+double-click still opens Settings then resets UI scale (pre-existing immediate Shift path).
  evidence: Blind Hunter; Alt path now uses the click/double-click timer; unifying Shift would be a separate behavior change.

- source_spec: `_bmad-output/implementation-artifacts/spec-logo-alt-click-audio-midi.md`
  summary: No automated tests for the logo gesture matrix (click, modifiers, plugin no-op).
  evidence: Blind Hunter; no existing Logo tests in Tests/; add only if gesture regressions become frequent.

- source_spec: `_bmad-output/implementation-artifacts/spec-logo-alt-click-audio-midi.md`
  summary: English user manual still absent while FR shortcut docs were extended.
  evidence: Blind Hunter; pre-existing gap (user-manual.md à venir).


## Deferred from: quick-dev spec-system-style-confirmation-modals (2026-07-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-system-style-confirmation-modals.md`
  summary: Sync confirmation gates still use nested modal loops on the message thread (re-entrancy risk with APVTS/ValueTree during the dialog).
  evidence: Blind Hunter; pre-existing pattern kept by spec; native OS modals do not remove nested-loop risk.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-style-confirmation-modals.md`
  summary: macOS sync native alerts use runModal and do not sheet-attach via withAssociatedComponent (sheet parenting is async-only in JUCE).
  evidence: Blind Hunter; framework limit; association still passed for Windows HWND parenting where available.


## Deferred from: quick-dev spec-rom-factory-names-export-folders (2026-07-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-rom-factory-names-export-folders.md`
  summary: No integration test that a successful ROM-bank device dump injects Matrix1000FactoryPatchNames into PatchModel/APVTS (MIDI dump path is hard to unit-mock).
  evidence: Blind Hunter; lookup unit tests cover the table; inject wiring is thin and reviewed manually.

- source_spec: `_bmad-output/implementation-artifacts/spec-rom-factory-names-export-folders.md`
  summary: Dirty snapshot after ROM factory name inject may disagree with a later hardware re-dump that still has blank name bytes.
  evidence: Blind Hunter; by design for editor UX until hardware UAT proves RAM name retention.


## Deferred from: quick-dev spec-patch-name-inline-edit-and-mutator-dual-line (2026-07-26)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-name-inline-edit-and-mutator-dual-line.md`
  summary: No automated GUI/unit tests for PatchNameDisplay caret editor, dual-line panel wiring, or interrupt-cancel property allowlist.
  evidence: Blind Hunter; only PatchNameEditRules empty-commit helper is unit-tested; rest covered by manual checklist.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-name-inline-edit-and-mutator-dual-line.md`
  summary: Loading a different patch that keeps the same displayed name may not fire tracked APVTS properties, so an in-progress rename might not auto-cancel.
  evidence: Blind Hunter / Edge Case Hunter; rare same-name reload with empty history; focus-loss still cancels on click-away.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-name-inline-edit-and-mutator-dual-line.md`
  summary: Device-type change mid-edit is not in the interrupt property allowlist.
  evidence: Edge Case Hunter; uncommon during a caret session; bank/patch/history/compare changes still cancel.

## Deferred from: quick-dev spec-confirmation-modal-button-order (2026-07-26)

- source_spec: `_bmad-output/implementation-artifacts/spec-confirmation-modal-button-order.md`
  summary: Win/Linux AlertWindow middle buttons (Keep/Discard/Internal) are mouse-only — no Tab focus or letter shortcut.
  evidence: Blind Hunter; Enter/Escape paths covered; a11y keyboard path for middle not in this story’s AC.

- source_spec: `_bmad-output/implementation-artifacts/spec-confirmation-modal-button-order.md`
  summary: Master Init overlay is still non-modal — Tab can move focus under the overlay so Escape/Enter miss the dialog.
  evidence: Edge Case Hunter; pre-existing overlay pattern; button LTR/Enter-on-dialog focus subtree is in scope, focus trap is not.

## Deferred from: quick-dev spec-bank-utility-import-export (2026-07-26)

- source_spec: `_bmad-output/implementation-artifacts/spec-bank-utility-import-export.md`
  summary: Re-export into an existing BANK N/PATCHES folder can leave orphan .syx files when a patch name changes between runs (old Pxx - OLDNAME.syx remains beside Pxx - NEWNAME.syx).
  evidence: Blind Hunter; overwrite of the same stem is intentional; clearing or slot-prefix cleanup needs a product choice later.

- source_spec: `_bmad-output/implementation-artifacts/spec-bank-utility-import-export.md`
  summary: No dedicated unit tests for the PatchManagerActionHandler bank transfer state machine (cancel/snapshot/restore/generation).
  evidence: Blind Hunter; pure helpers BankImportPlanner and bankExportFileStem are covered; MIDI hardware orchestration remains manual UAT.

- source_spec: `_bmad-output/implementation-artifacts/spec-bank-utility-import-export.md`
  summary: Mid-transfer device swap / reconnect is not re-validated beyond outbound-allowed checks already present.
  evidence: Blind Hunter; rare during a ~100-slot transfer; existing disconnect paths abort or fail restore messaging.

## Deferred from: quick-dev spec-patch-mutator-delete-confirmation (2026-07-26)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-delete-confirmation.md`
  summary: Delete-confirm AlertWindow checkbox uses a fixed 360×24 size without UI scale awareness.
  evidence: Blind Hunter; AlertWindow custom component; acceptable for V1 — revisit if high-DPI scale clips the row.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-delete-confirmation.md`
  summary: New Delete confirm gate is not listed in the confirmation-modal button-order audit inventory.
  evidence: Blind Hunter; LTR/Enter rules applied locally via configureOrderedAlertButtons; update that inventory in a follow-up if desired.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-delete-confirmation.md`
  summary: No automated coverage for NEVER WARN bypass or Don't-ask-again policy write (editor/UI path).
  evidence: Blind Hunter; handler Cancel/Continue covered; Settings/policy persistence remains manual UAT.

## Deferred from: quick-dev spec-patch-name-display-settings (2026-07-31)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-name-display-settings.md`
  summary: Optional second Settings control Patch Name Export (Hardware vs Musical names in Bank Utility / export stems), deferred to avoid confusing Display×Export combinations.
  evidence: Product scenario review; Display-only ships first; exports remain musical until a dedicated follow-up.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-name-display-settings.md`
  summary: Patch Mutator export folder/basename still uses the current model patch name, so Hardware Names display can yield BNK-style Mutator export stems until a dedicated musical resolve at freeze/export time.
  evidence: Blind Hunter; Bank Utility export path already forces musical resolve; Mutator freeze uses patchModel_->getName().

## Deferred from: quick-dev spec-settings-combobox-popup-display (2026-07-31)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-combobox-popup-display.md`
  summary: Settings ComboBoxes still never receive setUiScale; non-1.0 UI scale may leave popup item metrics/fonts unscaled.
  evidence: Blind Hunter; layoutRow only scales sliders; pre-existing, not introduced by popup-look wiring.

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-combobox-popup-display.md`
  summary: Default PopupMenuLook remains transparent on hand-built TSS::ComboBox; forgetting setPopupMenuLook can silently recreate blank/brown popups elsewhere.
  evidence: Blind Hunter; hardening the default look would touch shared popup infrastructure (Ask First in this spec).

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-combobox-popup-display.md`
  summary: Skin switch while a Settings combo popup is open leaves the open menu with stale colours until dismiss/reopen.
  evidence: Edge Case Hunter; setPopupMenuLook only updates stored look; same pattern as Header/WidgetFactory; AC covers reopen after skin change.

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-combobox-popup-display.md`
  summary: No automated assertion that Settings ComboBoxes receive a non-default PopupMenuLook after ctor/setSkin.
  evidence: Blind Hunter; verification remains build + manual UAT for this UI wiring fix.

## Deferred from: quick-dev spec-bug-midi-01-residual-panic-alert (2026-08-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-bug-midi-01-residual-panic-alert.md`
  summary: Header PANIC can overlap left-growing port/audio packets at high UI scale or narrow widths
  evidence: Absolute far-right placement has no reserved layout budget against PacketPlacer; reviewers flagged collision / negative panicX without clamp

- source_spec: `_bmad-output/implementation-artifacts/spec-bug-midi-01-residual-panic-alert.md`
  summary: Outbound consumer can busy-spin while pending SysEx remains and more SysEx are queued (didWork true without sleeping the gate)
  evidence: Blind Hunter; pre-existing processOutboundQueue/run pattern, not introduced by residual drain patch

## Deferred from: quick-dev spec-footer-synth-version-dot-format (2026-08-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-footer-synth-version-dot-format.md`
  summary: ~~No unit tests for footer device-version display formatting (1234→12.34, 116→1.16, dotted passthrough).~~ **Resolved 2026-08-02**: `DeviceVersionDisplayFormatTests` covers the display contract for `TSS::formatDeviceVersionForDisplay`.
  evidence: Blind Hunter; display formatter needs dedicated coverage so CI locks the Vxx.yy contract.

## Deferred from: quick-dev spec-header-port-names-uppercase (2026-08-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-header-port-names-uppercase.md`
  summary: Fixed-width header port comboboxes (and popups sized from that width) can clip long device/channel names harder once labels are uppercase.
  evidence: Blind Hunter; pre-existing 112px port combo + no ellipsis; uppercase may widen glyphs slightly — layout/tooltip work is out of scope for this display-only change.

## Deferred from: quick-dev spec-midi-synth-detection-retry (2026-08-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-midi-synth-detection-retry.md`
  summary: Failed presence retries rewrite lastError / warning logs on every Device Inquiry timeout while the synth stays absent.
  evidence: Blind Hunter; finishAsyncDeviceInquiryFailure path pre-existed; presence timer makes the write cadence more frequent.

- source_spec: `_bmad-output/implementation-artifacts/spec-midi-synth-detection-retry.md`
  summary: USB/interface reappear under a new OS device identifier leaves persisted From/To ids stale until the user reselects ports.
  evidence: Blind Hunter; port-id persistence mismatch is pre-existing host/driver behavior, not introduced by presence retry.

- source_spec: `_bmad-output/implementation-artifacts/spec-midi-synth-detection-retry.md`
  summary: No automated coverage for presence timer interval switching, busy-skip, or OS list-change sync path.
  evidence: Blind Hunter; only DeviceInquiryTrigger force-predicate unit tests were in scope.

- source_spec: `_bmad-output/implementation-artifacts/spec-midi-synth-detection-retry.md`
  summary: Legacy blocking waitForSysExResponse paths are outside asyncSysExCaptureActive_ and could still race a presence tick.
  evidence: Edge Case Hunter; async Device Inquiry / patch paths are gated; remaining sync wait usage is pre-existing and rare on the message thread.

## Deferred from: quick-dev spec-fix-github-actions-quality-gate (2026-08-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-fix-github-actions-quality-gate.md`
  summary: No regression test that Scripts/quality/ stays un-ignored (e.g. git check-ignore).
  evidence: Blind Hunter; future unanchored Quality/ rule could silently re-break tracking on ignorecase=true.

- source_spec: `_bmad-output/implementation-artifacts/spec-fix-github-actions-quality-gate.md`
  summary: requirements.txt uses a floating lizard pin (>=1.17.10,<2) that can drift CI metrics across minor releases.
  evidence: Blind Hunter; pin policy is product/ops preference outside this green-CI fix.

- source_spec: `_bmad-output/implementation-artifacts/spec-fix-github-actions-quality-gate.md`
  summary: Nesting scan strips only // comments, not block comments or brace literals — possible false positives.
  evidence: Blind Hunter; pre-existing lint_touched.py behavior, not introduced by tracking/CI wiring.

- source_spec: `_bmad-output/implementation-artifacts/spec-fix-github-actions-quality-gate.md`
  summary: Path gating uses startswith Source/Tests without normalizing backslashes for unusual Windows git output.
  evidence: Blind Hunter; pre-existing; CI runners currently use forward-slash paths.

- source_spec: `_bmad-output/implementation-artifacts/spec-fix-github-actions-quality-gate.md`
  summary: Exact needs list order equality is brittle to harmless YAML reorders; no assert quality-gate stays parallel to release-script-tests.
  evidence: Blind Hunter; acceptable contract strictness for now.

- source_spec: `_bmad-output/implementation-artifacts/spec-fix-github-actions-quality-gate.md`
  summary: Tests do not lock fetch-depth:0 on quality-gate checkout; shallow history can still starve three-dot diffs.
  evidence: Blind Hunter; workflow already sets fetch-depth:0; hardening the test lock is optional.

## Deferred from: quick-dev spec-device-unresponsive-presence-sysex-brake (2026-08-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-device-unresponsive-presence-sysex-brake.md`
  summary: Non–Device-ID SysEx during inquiry re-arms capture without rescheduling the timeout, so a noisy wire can still trip unresponsive.
  evidence: Edge Case Hunter; pre-existing inquiry re-arm path; worsened only by soft-abort consequence.

- source_spec: `_bmad-output/implementation-artifacts/spec-device-unresponsive-presence-sysex-brake.md`
  summary: No MidiManager unit fixture for soft timeout while detected → flag set → clear on success.
  evidence: Blind Hunter; timer/async capture hard to unit without deeper fakes.

- source_spec: `_bmad-output/implementation-artifacts/spec-device-unresponsive-presence-sysex-brake.md`
  summary: Host automation can still mutate APVTS while UI is locked; MIDI is dropped so plugin/synth can desync.
  evidence: Blind Hunter / Edge Case Hunter; same pattern as Compare lock today.

- source_spec: `_bmad-output/implementation-artifacts/spec-device-unresponsive-presence-sysex-brake.md`
  summary: Unsupported-but-detected + timeout prefers unresponsive overload footer over unsupported copy.
  evidence: Edge Case Hunter; rare Unknown Matrix-family path.

## Deferred from: quick-dev spec-user-message-ascii-encoding (2026-08-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-user-message-ascii-encoding.md`
  summary: Stale Compare footer wording with em dash remains in mutator export/compare implementation artifact.
  evidence: Blind Hunter; documentation drift, not runtime; outside this bugfix code path.

## Deferred from: quick-dev spec-dirty-unsaved-patch-ux-chantier-1 (2026-08-03)

- source_spec: `_bmad-output/implementation-artifacts/spec-dirty-unsaved-patch-ux-chantier-1.md`
  summary: `patchNotStoredInRam_` is not persisted across plugin/session reload after INIT without STORE.
  evidence: Edge Case Hunter; chantier 3 / session close is out of scope; in-memory flag is enough for live leave prompts.

- source_spec: `_bmad-output/implementation-artifacts/spec-dirty-unsaved-patch-ux-chantier-1.md`
  summary: No PluginProcessor-level test that leave-after-INIT (clean + notStored) blocks via real policy+modal choice enum.
  evidence: Blind Hunter; handler harness still mocks bool `confirmPatchContextChange`; policy unit-tested separately.

- source_spec: `_bmad-output/implementation-artifacts/spec-dirty-unsaved-patch-ux-chantier-1.md`
  summary: Persist Store while MIDI outbound blocked aborts leave with no dedicated footer beyond existing STORE silence.
  evidence: Blind/Edge Hunter; tryPersist returns false and stays; footer polish can wait unless real-world confusion appears.

- source_spec: `_bmad-output/implementation-artifacts/spec-dirty-unsaved-patch-ux-chantier-1.md`
  summary: If Persist succeeds then Mutator history Cancel aborts navigation, the patch may already be STORED/saved while the user remains on the slot.
  evidence: Edge Case Hunter; acceptable (work is safe); deferring Persist until both gates would change gate ordering semantics.

## Deferred from: quick-dev spec-mt4-bridge-presence-device-inquiry (2026-08-06)

- source_spec: `_bmad-output/implementation-artifacts/spec-mt4-bridge-presence-device-inquiry.md`
  summary: Bridge teVirtualMIDI merged bidirectional `MT4 Port N` should move to real separate Input/Output virtual endpoints (`MT4 Input N` / `MT4 Output N`) — not rename-only — to match Scarlett-style non-echo wiring for the Emagic community.
  evidence: Lab presence flap with MIDI-OX still seeing identity replies; merged create was chosen to dodge identical IN/OUT name collisions; Matrix-Control capture filter is the first fix; Bridge port-model rework is sequenced next in unitor-win64-driver.

- source_spec: `_bmad-output/implementation-artifacts/spec-mt4-bridge-presence-device-inquiry.md`
  summary: Async patch one-shot still re-arms via callAsync after non-patch SysEx (same steal race pattern as Device Inquiry had).
  evidence: MidiManagerAsyncPatch.cpp armAsyncSinglePatchCapture; out of presence-flap scope; same optional filter pattern could apply later.

## Deferred from: quick-dev spec-dirty-unsaved-patch-ux-chantier-3 (2026-08-22)

- source_spec: `_bmad-output/implementation-artifacts/spec-dirty-unsaved-patch-ux-chantier-3.md`
  summary: Plugin editor close in a DAW host has no reliable JUCE pre-destroy hook; at-risk close warning is not shown when the host tears down the editor without going through Standalone quit/close paths.
  evidence: PluginEditor destructor clears modal gates before teardown; AudioProcessorEditor has no portable closeButtonPressed equivalent in plugin mode.

- source_spec: `_bmad-output/implementation-artifacts/spec-dirty-unsaved-patch-ux-chantier-3.md`
  summary: DAW project quit, plugin unload, and `getStateInformation` cannot show a blocking FR-51-family modal (no message-thread UI during processor teardown).
  evidence: JUCE host lifecycle; `releaseResources` / destructor paths are unsuitable for AlertWindow; best-effort coverage is Standalone-only.

- source_spec: `_bmad-output/implementation-artifacts/spec-dirty-unsaved-patch-ux-chantier-3.md`
  summary: `patchNotStoredInRam_` is still not persisted in session state — reloading a DAW project after INIT-without-STORE will not re-prompt until the user edits or INIT again.
  evidence: Chantier-1 deferred-work retained; chantier 3 uses live in-memory risk only at close hooks.

## Deferred from: build spec-patch-manager-nav-debounce (2026-08-23)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-manager-nav-debounce.md`
  summary: No settleInProgress guard if the user clicks Next/Previous again while the unsaved-edit confirm modal is open during Internal settle.
  evidence: Edge Case Hunter; confirm is typically a blocking modal, nested message-loop re-entry is rare; revisit if UAT sees nested navigations during the dialog.

## Deferred from: code review of spec-12-1-spike-undomanager-on-apvts-with-one-slider-and-midi-proof (2026-08-24)

- Gestes clavier / double-clic sans `ScopedDragNotification` sur `TSS::Slider` — story 12-4 couvre le groupement flèches clavier.

- Pas de test deux drags consécutifs ni invalidation redo — hors périmètre spike ; à couvrir quand la pile undo sera complète.

- Risque pollution undo par écritures programmatiques APVTS après branchement UndoManager — pattern `nullptr` déjà en place ; audit complet prévu story 12-5.

- Helper `sysExMatchesRemoteEdit` dupliqué entre spike tests et `PatchParameterSysExDispatcherTests` — dette test mineure, extraction partagée optionnelle.

## Deferred from: build spec-cap-3-undo-redo-keyboard-shortcuts (2026-08-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-cap-3-undo-redo-keyboard-shortcuts.md`
  summary: No automated assertion that PluginEditor::tryHandleEditorialUndoRedoKey calls classifyEditorialUndoRedoShortcut — helper tests alone stay green if the editor reverts to getTextCharacter matching.
  evidence: Verification Gap Reviewer; EditorialUndoRedoShortcutTests cover the pure helper only; PluginEditor keyPressed harness still deferred from story 12-4.

- source_spec: `_bmad-output/implementation-artifacts/spec-cap-3-undo-redo-keyboard-shortcuts.md`
  summary: No automated check that JucePlugin_EditorRequiresKeyboardFocus stays 1 after configure — hosted Cmd+Z delivery can regress with a green unit-test run.
  evidence: Verification Gap Reviewer; currently verified by inspecting generated Defs.txt and manual Live UAT.

- source_spec: `_bmad-output/implementation-artifacts/spec-cap-3-undo-redo-keyboard-shortcuts.md`
  summary: Escape overlay blocking list is wider than the editorial-undo modal guard (e.g. Settings / native alerts / popups) — pre-existing asymmetry.
  evidence: Blind Hunter; undo modal guard unchanged in CAP-3; revisit only if UAT shows Cmd+Z leaking through overlays Escape already treats as blocking.

## Deferred from: build spec-vcf-vca-dco-mix-balance-ui (2026-08-27)

- source_spec: `_bmad-output/implementation-artifacts/spec-vcf-vca-dco-mix-balance-ui.md`
  summary: Verify the longer "DCO 2 | DCO 1 MIX" ParameterCell label fits without clipping at current Patch Edit label width.
  evidence: Blind Hunter; Label uses drawText without ellipsis; UAT visual check preferred over layout redesign in this oneshot.

- source_spec: `_bmad-output/implementation-artifacts/spec-vcf-vca-dco-mix-balance-ui.md`
  summary: User manual VCF/VCA bullet still says generic "balance des oscillateurs" without the new on-screen label.
  evidence: Blind Hunter; Documentation/Users/manuel-utilisateur.md; docs pass optional after UAT.

- source_spec: `_bmad-output/implementation-artifacts/spec-vcf-vca-dco-mix-balance-ui.md`
  summary: ~~No automated or TestSliders harness coverage for reverseHorizontalUi fill and left/right key mapping.~~ **Superseded 2026-08-27**: reverseHorizontalUi removed after UAT; gesture stayed normal.

- source_spec: `_bmad-output/implementation-artifacts/spec-vcf-vca-dco-mix-balance-ui.md`
  summary: Parameter IDs remain kBalance / vcfVcaBalance while UI and Oberheim docs say Mix — rename would touch SysEx maps and automation IDs.
  evidence: Blind Hunter; intentional keep for this UI-only change; unreleased but still a wider chore.

## Deferred from: spec-patch-mutator-playable-calibration (2026-08-29)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playable-calibration.md`
  summary: Family-gesture coupled moves during jitter (envelope contour / Frequency+Resonance as a family) remain post-pass only.
  evidence: Addendum Must track #2; Blind Hunter — Frequency+Resonance rescue is post-apply, not coordinated during jitter.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playable-calibration.md`
  summary: Kindred LFO “rates that breathe” soft-avoid (very slow + deep toward volume) not implemented.
  evidence: Addendum Must track #4 / A6.5 LFO soft guidance; no LFO Speed/Amplitude Kindred policy.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playable-calibration.md`
  summary: Hard Amp floor when an LFO is the sole VCA opener (MM relay + dead VCA2←ENV2) not implemented.
  evidence: Addendum A6.5 LFO escalation; only ENV1/ENV3 risk-source floors exist today.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playable-calibration.md`
  summary: Sync-specific CHOIX that widens toward Wild still uses generic MODE choice-step limits.
  evidence: Addendum A7.1 Sync freer toward Wild; Blind Hunter.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playable-calibration.md`
  summary: MM risk Amount clamp may over-limit intentional strong positives on risk destinations.
  evidence: Addendum focuses on unfavorable (esp. negative) Amounts; current clamp is a hard window — Ask First retune.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playable-calibration.md`
  summary: Legacy Amount/Random APVTS descriptors remain for migration while MODE/PITCH drive MUTATE.
  evidence: Spec Always allows migration leftovers; Blind Hunter noted host-automation surface — follow-on cleanup.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playable-calibration.md`
  summary: Should items not shipped — guard indicator, dead→playable golden, Unison/Keyboard LOCK through Warp, measured Noise inject.
  evidence: Spec Ask First / Should; deferred to keep Must shippable.

## Deferred from: review of spec-patch-mutator-playability-unit-tests.md (2026-08-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playability-unit-tests.md`
  summary: ROM corpus under Tests/Fixtures/Patches/ROM/ is still untracked and must be committed before CI can stay green.
  evidence: Suite loads 16 listed paths from that tree; clean checkout without those files fails corpus_romFixturesArePresent.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playability-unit-tests.md`
  summary: After MM opener restore, wave-select cardinality and mix-vs-silent-DCO guards are not re-armed (only filter + MM role guards).
  evidence: Edge/blind review of finishMatrixModPass; corpus currently green but a restored MM→mix path could theoretically reopen a silence class.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-playability-unit-tests.md`
  summary: Oracle skips VCA2 floor when any live MM→VCA2 exists, without checking opener amount adequacy.
  evidence: Edge hunter on checkAmplitudePath / matrixModDrivesVca2Volume; production openers usually repair this, but oracle gap remains.

- source_spec: `_bmad-output/implementation-artifacts/spec-version-0-2-0-alpha-and-ci-green.md`
  summary: User manual still declares Version-Produit 0.1.2-alpha after product SSOT moved to 0.2.0-alpha.
  evidence: Documentation/Users/manuel-utilisateur.md front matter not in this story's Always; docs drift surfaced in review.

- source_spec: `_bmad-output/implementation-artifacts/spec-version-0-2-0-alpha-and-ci-green.md`
  summary: Standalone getApplicationVersion may show bare CMake version (0.2.0) while About shows PluginVersion with alpha suffix.
  evidence: Dual version surfaces pre-exist; About path was the story scope only.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-nav-focus-and-bank-marker.md`
  summary: No automated GUI checks for placeholder `-`/`--`, bank badge marker, or red focus colours (manual UAT only).
  evidence: Verification Gap / Blind Hunter — Core tests assert APVTS only; NumberBox harness has no DisplayState assertions.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-nav-focus-and-bank-marker.md`
  summary: No unit test for PluginProcessor session/startup reset of established+focus, nor for NumberBox-accepted patch establish path.
  evidence: Verification Gap — resetInternalPatchCoordinatesToDefaults and applyAcceptedPatchNumberChange lack Tests/ coverage.

## Deferred from: code review of spec-patch-nav-focus-and-bank-marker.md (2026-09-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-nav-focus-and-bank-marker.md`
  summary: Matrix-6/6R gray-empty bank box and establish/OPEN-without-bank paths have no dedicated unit coverage; Verification lists manual UAT only.
  evidence: Acceptance Auditor / Blind Hunter — new handler tests are Matrix-1000-only.

## Deferred from: review of spec-patch-mutator-flat-export.md (2026-09-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-flat-export.md`
  summary: Direct `exportMutatorHistory` (non-session) does not clear leftover nested `Mxx/` or old `Initial.syx` when writing into a non-empty folder.
  evidence: Edge Case Hunter — GUI export uses session Overwrite/Keep which clears or creates fresh; leftover pollution only hits the direct API / unclean folder path.

## Deferred from: one-shot NumberBox edit border and font (2026-09-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-numberbox-edit-border-and-font.md`
  summary: External setValue / setDisplayState / setFocusHighlight while the TextEditor is open can desync the field or leave focus colour intent unused.
  evidence: Pre-existing editor lifecycle; Blind Hunter — not introduced by the edit border/font change.

- source_spec: `_bmad-output/implementation-artifacts/spec-numberbox-edit-border-and-font.md`
  summary: Editor seeds unpadded currentValue_ while idle display uses zero-padded cachedValueText_.
  evidence: Pre-existing showEditor text path; more noticeable now that font size matches display.

- source_spec: `_bmad-output/implementation-artifacts/spec-numberbox-edit-border-and-font.md`
  summary: TestNumberBoxes has no double-click edit, border-over-editor, or font-parity coverage.
  evidence: Blind Hunter — harness only shows static scale/focus samples.

- source_spec: `_bmad-output/implementation-artifacts/spec-numberbox-edit-border-and-font.md`
  summary: System display scale change mid-edit (e.g. window moved between monitors) does not re-layout the editor until resize/scale API.
  evidence: Blind Hunter edge case; paint snaps stroke independently of editor bounds.

- source_spec: `_bmad-output/implementation-artifacts/spec-numberbox-edit-border-and-font.md`
  summary: TextEditor caret and remaining colour IDs are unset; default caret may clash with NumberBox chrome.
  evidence: Pre-existing showEditor colour setup; transparent outlines unchanged.

## Deferred from: review of spec-master-edit-hide-matrix-6.md (2026-09-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-master-edit-hide-matrix-6.md`
  summary: PRD/epic FR-46 still describes MASTER EDIT as grayed on Matrix-6/6R while the UI now hides the column content.
  evidence: Spec Ask First blocked PRD wording updates; product docs and shipped UX will drift until a dedicated copy pass.

- source_spec: `_bmad-output/implementation-artifacts/spec-master-edit-hide-matrix-6.md`
  summary: MasterEditGate hide-predicate tests live in DeviceAudioInputPreferenceTests.cpp rather than a dedicated Core test file.
  evidence: Blind Hunter — mixed suites; functional coverage exists, file split is cleanup only.

## Deferred from: code review of spec-plugin-modals-always-on-top.md (2026-09-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-plugin-modals-always-on-top.md`
  summary: No automated regression check that raise-before/after runs around FileChoosers and Mutator Delete; z-order stays manual-smoke only.
  evidence: Verification Gap review — dropping a raise would still leave build/lint/unit tests green; project GUI modality is validated manually.

## Deferred from: code review of spec-gui-lock-dimming-film-holes.md (2026-09-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-gui-lock-dimming-film-holes.md`
  summary: Film does not continuously trap keyboard focus; Tab may still reach body controls under the dimming film after the initial giveAwayKeyboardFocus.
  evidence: Edge/Blind review — binders steal focus only on lock transitions; Mutator lockOnCompare=false; no ongoing focus filter for film-covered regions.

- source_spec: `_bmad-output/implementation-artifacts/spec-gui-lock-dimming-film-holes.md`
  summary: COMPARE hole may drift if Mutator re-layouts the button without a MainComponent resize or lock-property APVTS change (only a one-shot async retry covers empty bounds).
  evidence: Edge/Blind review — hole refresh is driven by shell resized + lock APVTS props, not Mutator-local layout callbacks.

- source_spec: `_bmad-output/implementation-artifacts/spec-gui-lock-dimming-film-holes.md`
  summary: No automated tests for MainComponent film attach, Header/Footer/COMPARE hole assembly, LockDimmingFilm::hitTest/paint wiring, or binder click-block cutover — only LockDimmingFilmPolicyTests (pure helpers).
  evidence: Verification Gap review (2026-09-05 second pass) — omitting attach or breaking component hitTest still leaves policy unit tests green.

## Deferred from: review of spec-bank-export-dot-filename-display.md (2026-09-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-bank-export-dot-filename-display.md`
  summary: Sibling done-specs / deferred notes may still document Bank Utility export as `Pxx - {Name}` after the separator changed to `Pxx. {Name}`.
  evidence: Blind Hunter — `spec-bank-utility-import-export.md` and an orphan-file deferred entry still use the hyphen form. Factory fixtures were renamed to `Pxx.` (`353488f5`; Ask First resolved keep in code review 2026-09-05).

## Deferred from: code review of spec-bank-export-dot-filename-display.md (2026-09-05)

- No IMPORT backfill unit test for new `Pxx.` stems — parse SSOT covered; Bank Import only shares the parser.
- Hand-edited empty-after-dot stems (`P76.` / `P76. `) fall back to raw stem in `stemForFilenameReconcile` — export never emits these; empty-vs-nonmatch API ambiguity.
- Manual hardware smoke (EXPORT → Finder → OPEN FILE NAMES / combo / SYSEX NAMES) — scheduled next week; not a code-review blocker.

- source_spec: `_bmad-output/implementation-artifacts/spec-version-0-3-0-alpha.md`
  summary: User manual still declares Version-Produit 0.1.2-alpha after product SSOT moved to 0.3.0-alpha.
  evidence: Documentation/Users/manuel-utilisateur.md front matter out of bump scope; prior 0.2.0 deferred entry remains and this bump widens the drift.

- source_spec: `_bmad-output/implementation-artifacts/spec-version-0-3-0-alpha.md`
  summary: CONTRIBUTING.md still uses v0.2.0-alpha as the worked alpha release example.
  evidence: Blind Hunter on version bump; example-only, not required for About/PluginVersion SSOT.

- source_spec: `_bmad-output/implementation-artifacts/spec-version-0-3-0-alpha.md`
  summary: Tracked empty CHANGELOG.md has no 0.3.0-alpha / Unreleased stub after the product version bump.
  evidence: Blind Hunter; changelog hygiene not in Intent; empty file pre-existed.

## Deferred from: oneshot review of spec-patch-nav-internal-header-reload-bank-reclick.md (2026-09-07)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-nav-internal-header-reload-bank-reclick.md`
  summary: Sibling done spec still describes Internal header reclaim as device-dump/editor reload only, omitting Set Bank + Program Change recall.
  evidence: Blind Hunter; historical done artifact left untouched in this bugfix.

## Deferred from: spec-matrix-1000-silent-patch-stuck (2026-09-07)

- source_spec: `_bmad-output/implementation-artifacts/spec-matrix-1000-silent-patch-stuck.md`
  summary: MasterModel::setChoiceIndex still writes the raw CHANNEL menu index into byte 11 only; non-mapper callers can recreate the silent-Matrix bug.
  evidence: Intentional generic accessors; live APVTS path uses MidiChannelMasterCodec via ApvtsMasterMapper; remaining risk is tests or future call sites that bypass the codec.

- source_spec: `_bmad-output/implementation-artifacts/spec-matrix-1000-silent-patch-stuck.md`
  summary: MasterParameterSysExDispatcherTests still seeds midiChannel via MasterModel::setChoiceIndex without composing Omni/Mono.
  evidence: Pre-existing test fixture pattern outside this diff; production CHANNEL edits go through the mapper.

## Deferred from: code review of spec-syx-drag-drop-load.md (2026-09-07)

- source_spec: `_bmad-output/implementation-artifacts/spec-syx-drag-drop-load.md`
  summary: Multi-file drop reject (kDropRejectedMultiFile) lives only in PluginEditor with no automated test.
  evidence: handleSyxFilesDropped gates files.size()!=1 before Core; DropLoad harness cannot see StringArray without extracting a Core-visible helper; GUI entry remains manual per Core testing policy.

- source_spec: `_bmad-output/implementation-artifacts/spec-syx-drag-drop-load.md`
  summary: Successful .syx drop may briefly show Computer Patches scan-summary footer before load-success footer.
  evidence: scanAndPublishFolder publishes scan footer before loadSelectedPatchFileImmediately; same pattern as Open; Implementation Notes already call it out.

## Deferred from: code review of spec-syx-drag-drop-load.md (2026-09-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-syx-drag-drop-load.md`
  summary: Reconfirmed — multi-file drop reject remains GUI-only with no automated coverage.
  evidence: Same as 2026-09-07 entry; re-review layers agreed defer (Core testing policy).

- source_spec: `_bmad-output/implementation-artifacts/spec-syx-drag-drop-load.md`
  summary: Reconfirmed — successful drop may flash scan-summary footer before load success.
  evidence: Same as 2026-09-07 entry; Open-parity; still deferred.

## Deferred from: spec-system-init-syx-filenames.md (2026-09-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: User manual still does not spell the full OS Application Support path to the system Init/ folder.
  evidence: Product intent hides the folder; documenting the exact path is support/docs polish deferred from this Build.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: Decision-log D-042 still mentions a stale “Reset all Master to default” mockup label wording.
  evidence: Chrome locked to UTILITY/INIT; D-034/D-035 updated this Build; D-042 hygiene left for a docs pass.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: openMasterGlobalInitConfirmDialog duplicates openMasterInitConfirmDialog layout/focus wiring.
  evidence: Both work; shared helper would be a follow-up DRY cleanup, not required for acceptance.

## Deferred from: spec-settings-delete-init-template.md (2026-09-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-delete-init-template.md`
  summary: DONE (promoted to open Patch on Settings Init resume 2026-09-09) — SAVE AS INIT silent null-deps no-op is tracked as unchecked `[Review][Patch]` on both Settings Init specs (not deferred).
  evidence: Was deferred during DELETE-only pass; combined resume keeps it as actionable patch.

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-delete-init-template.md`
  summary: Live fixed Init/ no-arg Writer/service resolve path is not covered by an AppData round-trip test.
  evidence: Pre-existing SAVE AS INIT verification gap; DELETE logic is covered via injectable tempDir overloads.

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-delete-init-template.md`
  summary: Master LOAD via loadMasterFromUserFile has no unit test that a failed load leaves MasterModel bytes unchanged.
  evidence: Master UTILITY LOAD from prior SAVE AS INIT story; out of DELETE scope.

## Deferred from: code review of spec-system-init-syx-filenames.md + spec-settings-delete-init-template.md (2026-09-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: DONE (superseded) — STORE-after-INIT name-required gate shipped in `spec-store-after-init-name-required.md`. Combined Settings Init review resumed 2026-09-09 (GPC B); Review Findings Decision→Defer “resume after PATCH NAME” closed as Decision→Defer→Done on both Settings Init specs.
  evidence: Former chantier-first reminder; product STORE gate implemented 2026-09-09; resume review refreshed findings.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: Reconfirmed — live fixed Init/ no-arg Writer/service resolve path still lacks an AppData round-trip unit test.
  evidence: Combined review verification-gap; tempDir overloads cover I/O; construction supplier not asserted.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: Reconfirmed — `loadMasterFromUserFile` failure path has no assert that MasterModel bytes stay unchanged.
  evidence: Combined review verification-gap; success round-trip covered only.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: After Internal Patches INIT, Mutator export/history basename paths can still use `* INIT *` from `patchModel_->getName()` with no sentinel gate.
  evidence: Combined review Blind Hunter; frozen AC only gates Computer Patches Save/Save As.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: Master UTILITY SAVE AS file chooser starts at process CWD (`Master.syx` under empty File), not Documents/app-data.
  evidence: Combined review Blind Hunter; AC requires user `.syx` chooser, not a specific start folder.

## Deferred from: spec-patch-name-display-modes.md (2026-09-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-name-display-modes.md`
  summary: DONE (superseded) — STORE-after-INIT pending-action + name-required arm/cancel/success wired in `spec-store-after-init-name-required.md`. Audition SysEx suppressed on pending-STORE name commit (STORE `sendPatch` alone). Resume Settings Init combined review next.
  evidence: Former UI-only Build follow-up; product STORE gate implemented 2026-09-09.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-name-display-modes.md`
  summary: DONE (covered by STORE gate consumer) — name-required cancel/empty outcome aborts pending STORE (no SysEx); Core unit tests lock sentinel STORE gate + hook invoke; GUI cancel path remains manual / harness.
  evidence: Former verification-gap; STORE wiring Build asserts Core gate; Escape/blur GUI outcome still best checked manually or in TestComponent.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-name-display-modes.md`
  summary: DONE — Settings Init / DELETE Review Findings refreshed on resume 2026-09-09; Decision→Defer “resume after PATCH NAME” closed as Decision→Defer→Done.
  evidence: Blind Hunter cross-spec staleness; resume review completed the refresh.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-name-display-modes.md`
  summary: DONE — STORE wiring done; Settings Init combined review resumed 2026-09-09 (no further “implement modes first” gate).
  evidence: Blind Hunter overlapping deferred-work next-steps; historical reminder closed by resume.

## Deferred from: spec-store-after-init-name-required.md (2026-09-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-store-after-init-name-required.md`
  summary: DONE — paused combined Settings Init code review resumed 2026-09-09 (GPC B); Review Findings refreshed; Decision→Defer PATCH NAME/STORE closed.
  evidence: GPC B / Build AC; STORE gate shipped; resume completed.

## Deferred from: code review resume of spec-system-init-syx-filenames.md + spec-settings-delete-init-template.md (2026-09-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: Reconfirmed on resume — live fixed Init/ no-arg Writer/service resolve path still lacks an AppData round-trip unit test.
  evidence: Resume verification-gap; tempDir overloads cover I/O; no-arg path unpinned.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: Reconfirmed on resume — `loadMasterFromUserFile` failure path has no assert that MasterModel bytes stay unchanged.
  evidence: Resume verification-gap; success round-trip covered only.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: Reconfirmed on resume — Mutator export/history basename can still use sentinel `* INIT *` (out of Settings Init AC).
  evidence: Out of frozen Computer Patches Save/Save As scope; unchanged.

- source_spec: `_bmad-output/implementation-artifacts/spec-system-init-syx-filenames.md`
  summary: Reconfirmed on resume — Master UTILITY SAVE AS chooser starts at process CWD.
  evidence: UX polish; AC does not require Documents start folder.

- source_spec: `_bmad-output/implementation-artifacts/spec-store-after-init-name-required.md`
  summary: Automate `commitPatchNameRename(..., suppressAuditionSysEx)` against the MIDI outbound queue (true skips audition; false still auditions) — today only the bool policy helper is unit-tested.
  evidence: Verification-gap review 2026-09-09; invert suppress leaves helper/StoreSentinel green.

- source_spec: `_bmad-output/implementation-artifacts/spec-store-after-init-name-required.md`
  summary: Automate Editor pending-STORE outcome true → `executeInternalPatchStore` (and false → no STORE) beyond Core helpers; GUI Escape/blur remains manual/harness.
  evidence: Verification-gap review 2026-09-09; remove execute call leaves Core tests green.

- source_spec: `_bmad-output/implementation-artifacts/spec-store-after-init-name-required.md`
  summary: Optional Matrix-6/6R StoreSentinel assert that deferred rename+STORE does not double-send slot writes when audition would have used 0x01.
  evidence: Blind Hunter 2026-09-09; frozen one-write policy shared; M-1000 coverage present.

## Deferred from: code review of spec-store-after-init-name-required.md (2026-09-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-store-after-init-name-required.md`
  summary: Automate `PatchNameDisplayPanel` interrupt cancel when `isNameRequiredArmed()` (APVTS property change / redirect), including drag-armed sessions that may not report `isEditing()` — today only production code; no unit observer.
  evidence: Verification-gap review 2026-09-09; revert `|| isNameRequiredArmed()` leaves CI green; GUI manual/harness same as Escape/blur.

## Deferred from: review of spec-master-edit-sysex-debounce.md (2026-09-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-master-edit-sysex-debounce.md`
  summary: Strengthen Master Edit SysEx debounce tests to drive real PluginProcessor flush seam (not only the mirrored harness).
  evidence: Current unit tests mirror schedule/fire/cancel locally; restoring immediate dispatch or dropping processor cancel sites would still leave harness tests green. Spec AC allows harness + sync flush; Patch Manager/Mutator use real-object flush seams.

- source_spec: `_bmad-output/implementation-artifacts/spec-master-edit-sysex-debounce.md`
  summary: Add Master-aware coverage to editorial undo/redo MIDI tests for cancelPending of Master debounce.
  evidence: performEditorialUndo/Redo cancel Master debounce beside Matrix Mod; UndoManagerEditorialUndoMidiTests has no Master enqueue assertion, so deleting those cancel calls would not fail CI.

## Deferred from: code review of spec-master-edit-sysex-debounce.md (2026-09-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-master-edit-sysex-debounce.md`
  summary: RECONFIRMED — strengthen Master Edit SysEx debounce tests to drive real PluginProcessor flush seam (not only the mirrored harness). See 2026-09-09 entry above.
  evidence: Blind Hunter + Verification Gap + Acceptance Auditor on commit 297a3e76; `flushMasterEditSysExDebouncerForTests` still unused by tests.

- source_spec: `_bmad-output/implementation-artifacts/spec-master-edit-sysex-debounce.md`
  summary: RECONFIRMED — Master-aware editorial undo/redo MIDI cancel coverage for Master debounce. See 2026-09-09 entry above.
  evidence: Blind Hunter + Verification Gap + Acceptance Auditor on commit 297a3e76; production cancel sites present, UndoManagerEditorialUndoMidiTests still Matrix-Mod-only.

## Deferred from: build review of spec-computer-patches-multi-drop-virtual-list.md (2026-09-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-multi-drop-virtual-list.md`
  summary: PATCH NAME drag overlay for multi/folder/junk selections has no automated coverage (manual Finder check only).
  evidence: Verification-gap review; repo convention and spec Verification mark GUI blink/overlay as manual; Core drop matrix is unit-tested.

## Deferred from: code review of spec-computer-patches-multi-drop-virtual-list.md (2026-09-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-multi-drop-virtual-list.md`
  summary: Sibling `spec-syx-drag-drop-load.md` still documents multi-file reject (“one .syx at a time”) after this feature accepts multi/folder drops.
  evidence: Blind Hunter; other-spec SSOT hygiene — do not edit under this review’s patch loop.
- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-multi-drop-virtual-list.md`
  summary: PATCH NAME drag overlay / editor accept path still has no automated coverage (reconfirmed).
  evidence: Verification Gap; GUI convention + manual Finder; prior deferred entry remains valid.
- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-multi-drop-virtual-list.md`
  summary: Footer Loaded/Saved path-style middle truncate is untested in paint; APVTS asserts see full strings only.
  evidence: Verification Gap; GUI paint; spec Verification already lists manual Loaded/Saved readability.
- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-multi-drop-virtual-list.md`
  summary: No DropLoad-level test for multi-folder-only drops (two+ folders, no loose `.syx`).
  evidence: Blind Hunter; coverage gap — mix and multi-file covered.
- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-multi-drop-virtual-list.md`
  summary: No automated lock that Save As default folder prefers last real `kFolderPath` while a virtual list is active.
  evidence: Blind Hunter; `resolveDefaultSaveFolder` already prefers persisted folder — coverage only.

## Deferred from: code review (post-patches) of spec-computer-patches-multi-drop-virtual-list.md (2026-09-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-multi-drop-virtual-list.md`
  summary: Full-path Loaded/Saved footer strings are asserted via the same `formatReadablePatchLocation` helper used in production (tautological Core check).
  evidence: Verification Gap on post-patch re-review; paint middle-truncate already deferred; optional later assert on `getFullPathName()` without the helper.
- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-multi-drop-virtual-list.md`
  summary: Plural junk drag overlay `BAD FILES` still has no automated coverage (reconfirmed after post-patch re-review).
  evidence: Verification Gap; GUI convention + manual Finder; prior deferred entries remain valid.

## Deferred from: build review of spec-computer-patches-footer-first-load.md (2026-09-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-footer-first-load.md`
  summary: Tighten first-load footer tests (exact formatFirstLoadAfterScanMessage counts; OPEN+Prev/Next plain Loaded parity; cancel-then-nav no accidental combine).
  evidence: Blind Hunter oneshot review; soft startsWith/contains assertions and missing OPEN nav parity are coverage gaps, not product bugs.
- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-footer-first-load.md`
  summary: Extract shared scan-without-footer helper for OPEN/drop prepare paths to avoid future flash regressions.
  evidence: Blind Hunter; three near-duplicate scan+bump sites after oneshot.

## Deferred from: code review of spec-computer-patches-footer-first-load.md (2026-09-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-footer-first-load.md`
  summary: Cancel-then-nav assert that a later Prev/Next stays plain Loaded after gate cancel cleared the pending combine arm.
  evidence: Edge Case Hunter + Verification Gap; clears already on restore/abort; prior build deferred-work entry covers tighten suite.
- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-footer-first-load.md`
  summary: OPEN first-load then Prev/Next plain Loaded parity (Browser tests currently stop at combined first footer).
  evidence: Blind Hunter; already in build deferred-work tighten list.
- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-footer-first-load.md`
  summary: Shared scan-without-footer helper for OPEN / drop prepare (reconfirmed).
  evidence: Blind Hunter; already deferred from build review.
- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-footer-first-load.md`
  summary: No automated FooterPanel check that combined `Patch files:… — Loaded …` takes path-style truncation.
  evidence: Verification Gap Other findings; GUI paint convention — manual/smoke only.

## Deferred from: build review of spec-direct-slider-value-entry.md (2026-09-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-direct-slider-value-entry.md`
  summary: Double-click on a slider can still open empty drag/undo transactions because mouseDown always starts a gesture before the editor opens.
  evidence: Pre-existing ScopedDragNotification-on-mouseDown pattern; attachment begins an editorial transaction even when the value does not change.
- source_spec: `_bmad-output/implementation-artifacts/spec-direct-slider-value-entry.md`
  summary: Slider edit text/caret colours from sliderLookFromSkin are covered by Manual UAT only, not by a LookBuilders unit assert.
  evidence: Verification Gap; makeTestSliderLook hardcodes white; chrome already scoped to Manual UAT in the spec.

## Deferred from: code review of spec-direct-slider-value-entry.md (2026-09-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-direct-slider-value-entry.md`
  summary: Double-click on a slider can still open empty drag/undo transactions because mouseDown always starts a gesture before the editor opens.
  evidence: Reconfirmed in code review (Edge Case Hunter); same pre-existing ScopedDragNotification-on-mouseDown pattern as build review deferral.
- source_spec: `_bmad-output/implementation-artifacts/spec-direct-slider-value-entry.md`
  summary: Slider edit text/caret colours from sliderLookFromSkin are covered by Manual UAT only, not by a LookBuilders unit assert.
  evidence: Reconfirmed in code review (Verification Gap); chrome remains Manual UAT / optional LookBuilders follow-up.

- source_spec: `_bmad-output/implementation-artifacts/spec-numberbox-edit-caret-geometry.md`
  summary: NumberBox edit caret may vanish if control height is ever ≤ 4× border thickness T
  evidence: paintOverChildren returns early when H - 4T ≤ 0; not hit at CurrentPatchNumber sizes for 50–150% scales, but unverified for extreme scale/height pairs
- source_spec: `_bmad-output/implementation-artifacts/spec-numberbox-edit-caret-geometry.md`
  summary: No automated tests for NumberBox/slider edit caret geometry vs UI Scale
  evidence: paint-only contract; intentional manual smoke on UI Scale ladder instead of unit coverage

## Deferred from: build review of spec-slider-edit-caret-geometry.md (2026-09-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-slider-edit-caret-geometry.md`
  summary: Done NumberBox caret spec still documents the removed slider ScaledWidthCaret / thickness-only stack.
  evidence: This build overturned that contract for vertical geometry and deleted ScaledWidthCaretComponent; the companion done artifact was left unchanged to avoid editing NumberBox scope.

## Deferred from: code review of spec-slider-edit-caret-geometry.md (2026-09-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-slider-edit-caret-geometry.md`
  summary: Custom slider edit caret geometry and blink remain manual-only (no automated paint/geometry observer).
  evidence: Frozen Never forbids caret-geometry unit tests; Manual UI Scale smoke is the intentional gate; already covered for NumberBox/slider caret geometry vs UI Scale above.
- source_spec: `_bmad-output/implementation-artifacts/spec-slider-edit-caret-geometry.md`
  summary: Companion NumberBox caret spec still documents the removed slider ScaledWidthCaret / thickness-only stack.
  evidence: Reconfirmed in code review; same deferred item as build review of this spec (2026-09-11).

- source_spec: `_bmad-output/implementation-artifacts/spec-unison-matrix-1000.md`
  summary: No automated tests for StrigUnisonGateHelper ComboBox disable/clear when Keyboard Mode leaves UNISON.
  evidence: GUI helper + ComboBox outside Core unit-test harness; policy predicates covered; manual GUI checks remain the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-unison-matrix-1000.md`
  summary: No automated tests for PopupMenuBase/PopupMenuRenderer isItemEnabled select/draw gating used by disabled STRIG.
  evidence: Custom popup widgets have no existing unit-test pattern; regression would only show in manual trigger popup use.
- source_spec: `_bmad-output/implementation-artifacts/spec-unison-matrix-1000.md`
  summary: Master Unison Enable lacks a dedicated SysEx 0x03 encode/dispatch unit assert beyond ApvtsMasterMapper byte 169.
  evidence: Full master dump uses shared MasterParameterSysExDispatcher; Unison-specific coverage stops at packed buffer round-trip.

- source_spec: `_bmad-output/implementation-artifacts/spec-oberheim-owners-manuals-fidelity-repair.md`
  summary: SPLIT EDIT body / Split Example STEPs still OCR-damaged (hierarchy only was in scope).
  evidence: Review found truncated/mashed Split prose after MASTER/SPLIT heading move; primary repair order excluded Split body transcription.

- source_spec: `_bmad-output/implementation-artifacts/spec-oberheim-owners-manuals-fidelity-repair.md`
  summary: Secondary condensations remain in Patch Map 15–17, Cassette 21/22 steps, and VCF 23–25.
  evidence: Blind Hunter; outside surgical priority zones already restored (MIDI 00–05, ACT SENSE, Cassette Errors, VCF 21–22).

- source_spec: `_bmad-output/implementation-artifacts/spec-oberheim-owners-manuals-fidelity-repair.md`
  summary: Possible Matrix-6-only framing for Master Keyboard params 42/43; Spillover wrap rules for N+1/N+3 above channel 16 undocumented.
  evidence: maybe-false edge findings — settle with full Master Keyboard / Spillover PDF compare before inventing wrap text.

## Deferred from: spec-oberheim-owners-manuals-fidelity-audit.md (2026-09-12)

<!-- Resolved 2026-09-12: F1/F2 patched into oberheim-matrix-6-6r-owners-manual.md; F4 clarified as false alarm (simple ON/OFF checklist already present). -->

- source_spec: `_bmad-output/implementation-artifacts/spec-oberheim-owners-manuals-fidelity-audit.md`
  summary: Matrix-6R Creating A Patch `17. DC2 LEV` callout says ON; Preview p.99 and MD chart say BOTH.
  evidence: Preview `VALUE = BOTH`; MD STEP 3 chart Levers=BOTH vs callout ON; audit F1.
  <!-- Resolved 2026-09-12: callout set to BOTH. -->
- source_spec: `_bmad-output/implementation-artifacts/spec-oberheim-owners-manuals-fidelity-audit.md`
  summary: Matrix-6R `18. MIDI MONO` missing intro / Using MIDI MONO / BASIC CHANNEL lead-in / SPLIT note vs Preview p.77–79.
  evidence: MD has table + auto-change bullets only; audit F2.
  <!-- Resolved 2026-09-12: prose restored from Preview + CloudConverter. -->
- source_spec: `_bmad-output/implementation-artifacts/spec-oberheim-owners-manuals-fidelity-audit.md`
  summary: Spillover Split chart still not reconstructable from Preview p.71 OCR.
  evidence: Column-scrambled grid; unblock = clean table crop; audit F3. Best-effort annotated chart already in MD — do not invent cells.
  <!-- Resolved 2026-09-12: table corrected from Guillaume clean crop (MIDI OUT always N/N+1; row order 2/4 first). -->
- source_spec: `_bmad-output/implementation-artifacts/spec-oberheim-owners-manuals-fidelity-audit.md`
  summary: Patch Map Echo combination chart flattened vs Preview p.77 multi-state matrix.
  evidence: OCR unreliable for full matrix; unblock = clean crop; audit F4.
  <!-- Resolved 2026-09-12: CloudConverter picture text = simple ON/OFF checklist already in MD; Preview multi-state dump was noise. -->

## Deferred from: spec-settings-audio-midi-ui-scale-shortcuts.md (2026-09-14)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-midi-ui-scale-shortcuts.md`
  summary: ~~Settings modal keeps a fixed design height when the Audio/MIDI KEYBOARD row is hidden in plugin mode, leaving empty space at the bottom.~~ **Resolved 2026-09-16 (spec-remove-settings-keyboard-section)**: KEYBOARD section removed; remaining fixed-height vs HARDWARE LATENCY hide is covered by the earlier Settings height deferral (2026-09-03).
  evidence: ~~Same content-driven height debt as earlier Settings height deferrals; KEYBOARD section adds another mode-dependent row without shrinking `kDesignHeight`.~~
## Deferred from: code review of spec-settings-audio-midi-ui-scale-shortcuts.md (2026-09-14)

- No automated check that `PluginEditor` chrome shortcut actions fire (`openSettingsWindow`, UI Scale apply, Audio/MIDI dialog) — CONVENTIONS forbid GUI component unit tests; classifier-only coverage matches editorial undo; needs a harness approach later.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-sticky-footer-action-messages.md`
  summary: Export long-path middle-truncation in FooterPanel has no automated paint/unit coverage.
  evidence: Spec AC requires middle-truncate for long Export stickies; repo does not unit-test GUI paint — keep Standalone visual check.

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-sticky-footer-action-messages.md`
  summary: Delete with a stale selected retry index can fall through to root cascade delete messaging.
  evidence: Pre-existing deleteSelected control flow (retry branch only when hasRetry); not introduced by sticky copy — worth a dedicated guard story later.

## Deferred from: spec-patch-mutator-footer-contextual-help.md (2026-09-15)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-footer-contextual-help.md`
  summary: Scenario-named ContextualHelpOverlay unit tests exercise helpers only, not FooterPanel set/clear/paint or PatchMutatorPanel mouse/focus wiring.
  evidence: Verification-gap review; CONVENTIONS avoid GUI paint tests; Standalone UAT remains the consumer check.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-footer-contextual-help.md`
  summary: No automated census that all 22 Mutator controls are registered in the contextual-help map.
  evidence: Omitting a bind() still passes ContextualHelpOverlayTests; UAT hover-all-22 is the planned catch.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-footer-contextual-help.md`
  summary: Compare+other matrix row is not asserted against help overlay inactivity under the dimming film.
  evidence: Current test only reuses LockDimmingFilmPolicy; needs GUI/film interaction or Standalone Compare check.

## Deferred from: code review of spec-patch-mutator-footer-contextual-help.md (2026-09-15)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-footer-contextual-help.md`
  summary: HELP badge paint colours (white fill / dark glyph / white detail) have no automated assert.
  evidence: Tests only check `"HELP"` literal; CONVENTIONS avoid paint() unit tests — Standalone visual UAT.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-footer-contextual-help.md`
  summary: `CONVENTIONS.md` still lacks an ASCII-only UI punctuation section while project-context and `_bmad/custom/ascii-display-strings.md` document it.
  evidence: Agent-context / conventions sync; not a product runtime patch.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-footer-contextual-help.md`
  summary: ascii-display-strings checklist greps literals but does not call out consumer matchers (e.g. FooterPanel Loaded truncate) that must stay in sync with formatters.
  evidence: Agent-context doc polish after this review’s truncate finding.

## Deferred from: spec-sticky-footer-messages-inventory.md (2026-09-16)

- source_spec: `_bmad-output/implementation-artifacts/spec-sticky-footer-messages-inventory.md`
  summary: Keep a versioned in-repo copy of the sticky footer inventory (Desktop-only deliverable today).
  evidence: User asked for Desktop file; Blind Hunter noted no durable SSOT under `_bmad-output/` / Documentation for later casing work.

## Deferred from: spec-contextual-help-footer-grey.md (2026-09-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-contextual-help-footer-grey.md`
  summary: Older Mutator HELP footer spec still documents chrome as SkinColourId::kLabelText after HELP paint switched to ColourChart::kContextualHelpChrome (#B0B0B0).
  evidence: Docs drift only; product paint is correct. Update or annotate the historical decided rule when next touching that story artifact.

## Deferred from: spec-device-footer-disconnected-status.md (2026-09-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-device-footer-disconnected-status.md`
  summary: Done unresponsive presence spec still describes footer only as left-band overload copy; agents re-reading it miss DEVICE identity reacting to deviceMidiUnresponsive.
  evidence: Blind Hunter oneshot review; docs drift vs this FooterPanel fix — annotate or cross-link when next touching that artifact.
- source_spec: `_bmad-output/implementation-artifacts/spec-device-footer-disconnected-status.md`
  summary: Sticky/footer inventories and DEVICE contextual help do not document unresponsive → NOT CONNECTED + ERROR badge right-band state.
  evidence: Blind Hunter; inventory/help copy follow-up for later casing or help polish waves.

## Deferred from: review of spec-device-setup-cross-project-friction.md (2026-09-18)

- source_spec: `_bmad-output/implementation-artifacts/spec-device-setup-cross-project-friction.md`
  summary: Machine-defaults PropertiesFile load/modify/save has no inter-process lock; concurrent instances can race.
  evidence: Edge/Blind hunters; RMW in DeviceConnectionMachineDefaults write paths; settle with file lock or atomic replace if multi-instance conflict appears.
- source_spec: `_bmad-output/implementation-artifacts/spec-device-setup-cross-project-friction.md`
  summary: No unit round-trip for PropertiesFile load/save and no production call-site coverage for seed/write-through/open wiring.
  evidence: Verification-gap layer; needs injectable store seam or processor harness beyond current Core pure-helper style.
- source_spec: `_bmad-output/implementation-artifacts/spec-device-setup-cross-project-friction.md`
  summary: MIDI port sanitize/clear during syncMidiPortsFromState does not write through to machine defaults.
  evidence: Blind hunter; invalid seeded ids can reappear on the next fresh instance until the user re-selects ports.
- source_spec: `_bmad-output/implementation-artifacts/spec-device-setup-cross-project-friction.md`
  summary: MidiPortRoutingPropertyTests APVTS mirror omits new machine write-through calls.
  evidence: Verification-gap other finding; helper claim drift only.

## Deferred from: code review of spec-device-setup-cross-project-friction.md (2026-09-18)

- Reconfirmed (already listed under prior Build review of the same spec): concurrent PropertiesFile RMW races; sanitize/clear without machine write-through; no PropertiesFile / production call-site tests; MidiPortRoutingPropertyTests mirror drift.

## Deferred from: review of spec-settings-mutation-history-defrag.md (2026-09-19)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-mutation-history-defrag.md`
  summary: Sticky-footer inventory still lists the old short Defrag success string instead of formatDefragCompleteFooterMessage.
  evidence: Documentation inventory drift only; runtime footer is correct via PluginDisplayNames helper.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-mutation-history-defrag.md`
  summary: Sibling note in spec-system-init-syx-filenames.md still claims kComingSoon is owned by the Defrag History placeholder.
  evidence: Placeholder and kComingSoon are gone from Source; stale artifact cross-note only.

## Deferred from: review of spec-patch-mutator-mutate-retry-defrag-morph.md (2026-09-23)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-mutate-retry-defrag-morph.md`
  summary: No automated test that Patch Mutator MUTATE/RETRY recovery click opens Defrag confirm without stamping Mutate/Retry APVTS actions.
  evidence: Repo unit tests stay on Core; panel wiring is Standalone smoke. Engine recovery mirrors and Settings/limit Defrag paths are covered.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-mutate-retry-defrag-morph.md`
  summary: No automated test that Compare keeps MUTATE/RETRY disabled (no hover DEFRAG / no Defrag click) while recovery mirrors would otherwise be true.
  evidence: Compare lock is GUI-only via ActionEnabledPropertyListener; engine now clears recovery mirrors when Compare is active. Panel harness out of this chantier's test style.

## Deferred from: review of spec-input-gain-zero-db-text-entry.md (2026-09-23)

- source_spec: `_bmad-output/implementation-artifacts/spec-input-gain-zero-db-text-entry.md`
  summary: Coupler formatValue with parseValue so a custom display formatter cannot ship without a matching typed-text parser.
  evidence: Today only INPUT GAIN uses formatValue and it pairs parseValue; future formatters could revive the unit mismatch without a Slider-level guard.
- source_spec: `_bmad-output/implementation-artifacts/spec-input-gain-zero-db-text-entry.md`
  summary: Convert remaining positional SliderConfig aggregates (TestSliders, Settings hardware latency) to designated initializers after parseValue/allowedEditCharacters.
  evidence: Missing-field compiler warnings only; runtime defaults the new fields to empty/null.

## Deferred from: code review of spec-input-gain-zero-db-text-entry.md (2026-09-23)

- source_spec: `_bmad-output/implementation-artifacts/spec-input-gain-zero-db-text-entry.md`
  summary: No automated test that HeaderPanel constructs INPUT GAIN with makeInputGainSliderConfig (production wiring).
  evidence: SliderValueEntry covers the factory directly; HeaderPanel construction is outside that harness style. Reverting HeaderPanel to format-only would revive the bug in UI while unit tests stay green.

## Deferred from: review of spec-combobox-reclick-to-close.md (2026-09-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-combobox-reclick-to-close.md`
  summary: No automated coverage for ComboBox popup open/close / re-click dismiss.
  evidence: Repo has no modal popup open/close unit harness; GUI TestComboBoxes harness is visual only. Manual UAT covers the intent.

## Deferred from: code review of spec-combobox-reclick-to-close.md (2026-09-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-combobox-reclick-to-close.md`
  summary: Sticky suppressNextPopupOpen if armed and host mouseDown never arrives (next intentional open swallowed once).
  evidence: Intentional tradeoff — async/auto clear rejected (can race and reopen); left-only arm + consume-first makes path rare. Manual UAT if reported.
- source_spec: `_bmad-output/implementation-artifacts/spec-combobox-reclick-to-close.md`
  summary: No automated coverage for ComboBox popup open/close / re-click dismiss (reconfirmed).
  evidence: Verification Gap layer; still no Tests/ observers; already deferred above.

## Deferred from: review of spec-audio-from-none-no-device-mute.md (2026-09-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-from-none-no-device-mute.md`
  summary: No automated regression that empty Audio From never calls disableInputMonitoring / muteInput.
  evidence: Would need StandalonePluginHolder harness or seam; unit suite cannot observe JUCE holder mute Value today.
- source_spec: `_bmad-output/implementation-artifacts/spec-audio-from-none-no-device-mute.md`
  summary: Empty audioFromSourceId does not survive relaunch (initializeAudioProperties invents stereo/mono from channel mode).
  evidence: Pre-existing restore behavior outside this mute-banner fix; document or change only if product wants persisted NO INPUT.

## Deferred from: review of spec-audio-midi-combo-live-refresh.md (2026-09-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-midi-combo-live-refresh.md`
  summary: After dismiss-then-reopen, showPopup could no-op if the combo cannot show (disabled / no items / missing top-level), leaving the menu closed.
  evidence: maybe-false medium — Standalone on-screen editor normally has a desktop parent and items after rebuild; settle with UAT or a GUI harness that forces canShowPopup false after dismiss.
- source_spec: `_bmad-output/implementation-artifacts/spec-audio-midi-combo-live-refresh.md`
  summary: Unit tests never invoke populateInputPortCombo / populateOutputPortCombo / populateAudioFromCombo open-popup branches.
  evidence: Verification Gap — locking rebuildPreservingOpenPopup call order is the feasible CI lock; full populate path needs OS device mocking or a HeaderPanel GUI harness.

## Deferred from: code review of spec-audio-midi-combo-live-refresh.md (2026-09-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-midi-combo-live-refresh.md`
  summary: PopupMenuRenderer::drawSentinelBottomRule is unused; ScrollablePopupMenu paints its own rule (colour / API can drift).
  evidence: Cosmetic; wire shared helper or delete dead API in a later chrome pass.
- source_spec: `_bmad-output/implementation-artifacts/spec-audio-midi-combo-live-refresh.md`
  summary: ScrollablePopupMenu hardcodes sentinel item id 1 instead of a shared neutral constant.
  evidence: Avoid pulling MidiPortComboPopulation into widget paint; share only if a popup-layout constant is introduced.

## Deferred from: combo live-refresh smoke follow-up (2026-09-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-midi-combo-live-refresh.md`
  summary: Remember preferred audio interface and MIDI devices (interface + master keyboard) and restore them on hot-plug to reduce Settings friction.
  evidence: User request after smoke test; out of scope for open-popup refresh / sort / sentinel separator polish. Discuss as a follow-up Build.
  status: **Audio half resolved 2026-12-12** — `spec-preferred-audio-interface-hotplug-restore.md` (Standalone reopens the newest AudioDeviceProfiles interface on hot-plug unless the user voluntarily picked another setup while it was listed). **MIDI half (interface + master keyboard ports) stays deferred.**

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-midi-combo-live-refresh.md`
  summary: Emagic Unitor8/AMT8 ports can remain listed in CoreMIDI (and JUCE Audio/MIDI Settings) while the box is powered off; MT4/Oxygen disappear correctly via kMIDIPropertyOffline / USB removal. Soft power-off with USB still enumerated is not distinguishable from a live device without driver-specific heuristics.
  evidence: Cross-check 2026-09-24 — AMT8 still visible in JUCE settings when off; MT4 behaves like Oxygen; IOKit USB node often stays present; further investigation not recommended unless Emagic driver behaviour changes.

## Deferred from: review of spec-standalone-audio-finder-vs-cursor-launch.md (2026-09-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-audio-finder-vs-cursor-launch.md`
  summary: Add a recurring macOS post-build or CI plutil assert that Standalone Info.plist keeps NSMicrophoneUsageDescription equal to the frozen dialog string.
  evidence: Deleting MICROPHONE_PERMISSION_* would drop the usage key while unit tests and current GitHub Actions stay green; one-shot plutil already verified this pass.

## Deferred from: review of spec-port-combo-first-item-opt-in.md (2026-09-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-port-combo-first-item-opt-in.md`
  summary: No automated regression asserting default usesPortSentinelPopupChrome false and populatePortCombo / populateAudioFromCombo enable it.
  evidence: Would need ComboBox construction in unit tests or GUI harness; project unit suite prefers Core/pure helpers over ButtonLike popup paint.
- source_spec: `_bmad-output/implementation-artifacts/spec-port-combo-first-item-opt-in.md`
  summary: Audio From enables chrome with a one-off setter while MIDI uses MidiPortComboPopulation; no shared enablement helper.
  evidence: Single audio call site; extracting a helper is YAGNI until a third port-like list appears.

## Deferred from: code review of spec-port-combo-first-item-opt-in.md (2026-09-24)

- source_spec: `_bmad-output/implementation-artifacts/spec-port-combo-first-item-opt-in.md`
  summary: HeaderPanel keeps its own kPortSentinelItemId parallel to MidiPortComboPopulation::kPortSentinelItemId; paint gates on the MIDI helper constant only.
  evidence: Pre-existing dual constants both equal to 1; Audio From still uses HeaderPanel's local. Consolidate if/when Audio From stops owning a private sentinel id.

## Deferred from: Build scope split — M4L legacy formats (2026-09-25)

<!-- Consumed 2026-09-25: .m1km Settings LOAD landed in spec-m1km-master-import.md -->

## Deferred from: implementation of spec-m1km-master-import.md (2026-09-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-m1km-master-import.md`
  summary: Master drag-drop load is out of this chantier; when built, .m1km drops must reopen the same Groups/cascade choice modal used by Settings LOAD (Master settings only / Full Master / Cancel) before commit.
  evidence: Spec Intent + Design Notes; reusable MasterM1kmLoadChoiceDialog exists; drop path not wired.

## Deferred from: review of spec-m1kp-patch-import.md (2026-09-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-m1kp-patch-import.md`
  summary: Rename syx-branded patch-file APIs (loadPatchSysExFile, assessSinglePatchSyxFile, SinglePatchSyxRejectKind::kNotSyx, loadDroppedSingleSyxFile) now that .m1kp is also accepted.
  evidence: Multi-format gates landed; renames are mechanical churn across Core/GUI/tests beyond this import story.

- source_spec: `_bmad-output/implementation-artifacts/spec-m1kp-patch-import.md`
  summary: No automated GUI test that ComputerPatchesPanel wires formatOpenListDisplayName into combobox items.
  evidence: Core formatter dual-stem / (m1kp) labels are unit-tested; panel call site is GUI-only (project unit pyramid prefers Core helpers).

## Deferred from: code review of spec-m1kp-patch-import.md (2026-09-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-m1kp-patch-import.md`
  summary: Editor drag/drop accepts .m1kp only through untested PluginEditorFileDragDrop gate (pathLooksLikePatchFile / selectionLooksAcceptable).
  evidence: Core hasSupportedPatchExtension is unit-tested; DropLoad tests call loadDroppedComputerPatchFile and bypass the editor gate; project unit pyramid prefers Core helpers over GUI harness.

## Deferred from: code review of spec-m1kp-filename-as-patch-name.md (2026-09-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-m1kp-filename-as-patch-name.md`
  summary: Frozen intent in `spec-m1kp-patch-import.md` still says `.m1kp` PATCH NAME follows D-025 Settings; this feature renegotiates that for Computer Patches loads only.
  evidence: Two approved SSOTs conflict until the older frozen decision is amended or marked superseded.

## Deferred from: review of spec-m1km-master-import.md (2026-09-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-m1km-master-import.md`
  summary: PluginProcessor::tryDecodeMasterM1kmUserFile live-master-untouched before modal is not unit-tested (Core decode-without-commit is).
  evidence: Matrix-Control_Tests does not link PluginProcessorInitTemplates; settling would need Core extraction of the Settings decode gate or a processor harness.

## Deferred from: code review of spec-m1km-master-import.md (2026-09-26)

- source_spec: `_bmad-output/implementation-artifacts/spec-m1km-master-import.md`
  summary: Reconfirmed — PluginProcessor::tryDecodeMasterM1kmUserFile live-master-untouched before modal still untested at processor (Core decode-without-commit remains).
  evidence: Code review 592a1088..75095c63; Acceptance Auditor + Verification Gap; same harness barrier as 2026-09-25 entry.


## Deferred from: review of spec-master-file-drag-drop.md (2026-09-26)

- source_spec: `_bmad-output/implementation-artifacts/spec-master-file-drag-drop.md`
  summary: Editor Master drop routing (filesDropped / handleMasterFileDropped) has no automated coverage.
  evidence: Core MasterFileAssess is unit-tested; drop wiring is GUI-only; same Manual UAT pattern as prior syx drag-drop editor gates.

- source_spec: `_bmad-output/implementation-artifacts/spec-master-file-drag-drop.md`
  summary: Master drag chrome (LOAD MASTER / Orange / MASTER + DROP TO LOAD) has no automated coverage.
  evidence: Spec Code Map says do not GUI-test blink; Manual UAT remains the covering check.

- source_spec: `_bmad-output/implementation-artifacts/spec-master-file-drag-drop.md`
  summary: Mid-drag path-cache TOCTOU if Master file size/contents change while hovering (path key only).
  evidence: Same class as existing patch drag assess cache; settling would need size+modTime in the cache key for both Master and patch paths.

## Deferred from: code review of spec-master-file-drag-drop.md (2026-09-26)

- source_spec: `_bmad-output/implementation-artifacts/spec-master-file-drag-drop.md`
  summary: Reconfirmed — Editor Master drop routing (filesDropped / handleMasterFileDropped) has no automated coverage.
  evidence: Code review ff80039e..f6f80115; Verification Gap; GUI-only; Manual UAT / Core assess pyramid.

- source_spec: `_bmad-output/implementation-artifacts/spec-master-file-drag-drop.md`
  summary: Reconfirmed — Master drag chrome (LOAD MASTER / Orange / MASTER + DROP TO LOAD) has no automated coverage.
  evidence: Code review ff80039e..f6f80115; Verification Gap; no GUI harness by design; Manual UAT covering check.

- source_spec: `_bmad-output/implementation-artifacts/spec-master-file-drag-drop.md`
  summary: Reconfirmed — Mid-drag path-cache TOCTOU if Master file size/contents change while hovering (path key only).
  evidence: Code review ff80039e..f6f80115; Edge Case Hunter; same class as existing patch drag cache.

- source_spec: `_bmad-output/implementation-artifacts/spec-m1kp-drag-hover-patch-name.md`
  summary: Add a shared `PatchM1kpCodec` encode helper so tests stop hand-rolling little-endian int16 files.
  evidence: Blind Hunter oneshot review; decode exists without encode; assess test currently mirrors decode layout inline.

## Deferred from: oneshot review of spec-about-bmad-credit-footer.md (2026-09-26)

- source_spec: `_bmad-output/implementation-artifacts/spec-about-bmad-credit-footer.md`
  summary: About BMad credit footer is not reflected in epic/story About copy (e.g. story 7.10) or user-facing docs.
  evidence: Blind Hunter oneshot; product docs/stories describe About without the new credit line; docs update is outside this UI credit change.

## Deferred from: code review of spec-about-bmad-credit-footer.md (2026-09-26)

- source_spec: `_bmad-output/implementation-artifacts/spec-about-bmad-credit-footer.md`
  summary: Hover red `0xff9A131D` is duplicated in AboutPanel, AboutWindow, and SettingsWindow (no shared close-cross / link-hover SSOT).
  evidence: Blind Hunter; oneshot hors scope for Settings colour extract; third literal added with AboutTextLink hover.
- source_spec: `_bmad-output/implementation-artifacts/spec-about-bmad-credit-footer.md`
  summary: No automated assertion that BMad credit paints or that About panel height fits the credit stack.
  evidence: Verification Gap; project GUI/manual-test policy; Manual UAT / smoke covers About.
- source_spec: `_bmad-output/implementation-artifacts/spec-about-bmad-credit-footer.md`
  summary: No automated check that AboutTextLink click launches configured URLs (Email / GitHub / LinkedIn / BMad).
  evidence: Verification Gap; same GUI convention; smoke covered BMad click.

## Deferred from: review of spec-settings-interface-contextual-help.md (2026-09-27)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-interface-contextual-help.md`
  summary: No GUI-component unit test that FooterPanel::setContextualHelpOverlay no-ops when preference is HIDE (binder show path).
  evidence: CONVENTIONS forbid GUI component unit tests; pure isContextualHelpPreferenceEnabled / normalize helpers are covered; manual SHOW/HIDE smoke remains in the spec Verification section.

## Deferred from: code review of spec-settings-interface-contextual-help.md (2026-09-27)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-interface-contextual-help.md`
  summary: `hideClearsOverlayDetailPolicy` asserts the pure clear-on-HIDE helper then clears a local overlay; FooterPanel::valueTreePropertyChanged clear branch is not exercised by any unit test.
  evidence: Verification Gap + Blind Hunter; CONVENTIONS forbid GUI component unit tests; production still calls shouldClearContextualHelpOverlayForPreference; manual SHOW/HIDE smoke.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-interface-contextual-help.md`
  summary: No automated check that binder → FooterPanel::setContextualHelpOverlay no-ops when preference is HIDE (show-gate).
  evidence: Verification Gap; confirms build-review defer for the same gap; pure isContextualHelpPreferenceEnabled covered; GUI unit tests forbidden.

## Deferred from: code review of spec-settings-interface-info-message.md (2026-09-28)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-interface-info-message.md`
  summary: Leave-clear binder hover-only wiring (focus must not block HELP clear after mouseExit) has no automated check beyond pure `shouldClearContextualHelpOverlay` bools; binder `resolveHoveredControl` / `applyClearIfIdle` are untested.
  evidence: Verification Gap; CONVENTIONS forbid GUI component unit tests; pure gate retitled/covered; sticky/AUTO CLEAR pause depends on HELP actually clearing on leave — covered by manual smoke.

## Deferred from: review of spec-footer-sticky-severity-badge-chrome.md (2026-09-28)

- source_spec: `_bmad-output/implementation-artifacts/spec-footer-sticky-severity-badge-chrome.md`
  summary: Done spec `spec-settings-interface-info-message.md` still documents picto→cross and full-badge hit-zone; product contract text is historically contradictory until that artifact is annotated as superseded for chrome only.
  evidence: Done frozen specs are not rewritten in oneshot; KEEP/AUTO CLEAR contract there remains valid — chrome clauses only are obsolete. ColourChart close-square hover-fill defer removed in follow-up code review (2026-09-28): shipped hover recolors the cross via SkinColourId::kButtonTextHover only.

## Deferred from: code review of spec-footer-sticky-severity-badge-chrome.md (2026-09-28)

- source_spec: `_bmad-output/implementation-artifacts/spec-footer-sticky-severity-badge-chrome.md`
  summary: Unit tests claim “hit square only” via pure geometry helpers, but FooterPanel::updateSeverityBadgeHitAreaBounds wiring is not covered; a full-badge hit-zone regression would still leave StickyInfoMessagePolicyTests green.
  evidence: Verification Gap; CONVENTIONS forbid GUI component / paint unit tests; oneshot relies on manual smoke for click/hand-cursor scope.

## Deferred from: review of spec-patch-drag-load-patch-label.md (2026-09-28)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-drag-load-patch-label.md`
  summary: Done Master-drag / syx-drag specs still say valid Patch drag keeps header `PATCH NAME`; product now shows temporary `LOAD PATCH`.
  evidence: Historical done frozen artifacts are not rewritten in oneshot; new oneshot Intent is the live contract for Patch header chrome.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-drag-load-patch-label.md`
  summary: No automated coverage that valid patch/selection hover sets header to `LOAD PATCH` and invalid/exit restores `PATCH NAME`.
  evidence: Same gap as Master drag chrome (already deferred); CONVENTIONS discourage GUI-component unit tests; manual smoke remains the check.

## Deferred from: review of spec-device-setup-welcome-intro.md (2026-09-29)

- source_spec: `_bmad-output/implementation-artifacts/spec-device-setup-welcome-intro.md`
  summary: No automated check that DEVICE SETUP design height / fitted-line budget keeps rows and buttons usable with the longer body (+ firmware suffix).
  evidence: CONVENTIONS §8.5 forbids GUI/paint unit tests; intended coverage is human Standalone smoke with and without the firmware suggestion suffix.

## Deferred from: review of spec-window-modal-look-strategy.md (2026-09-29)

- source_spec: `_bmad-output/implementation-artifacts/spec-window-modal-look-strategy.md`
  summary: Standalone Audio Settings open path (handler registration / no stock fallback) is outside the unit-test binary because tests link router stubs.
  evidence: CMake unit target uses StandaloneAudioInputRouterStubs; covering show/handler would need a standalone-linked harness beyond this story's test style.
- source_spec: `_bmad-output/implementation-artifacts/spec-window-modal-look-strategy.md`
  summary: Matrix confirm Cancel/Escape→0, primary/Return→1, middle→2 mapping has no automated GUI coverage after the restyle.
  evidence: Core gate tests mock UI gates; CONVENTIONS avoid GUI modal-loop unit tests; manual confirm smoke remains.

## Deferred from: spec-window-modal-look-strategy.md smoke follow-up (2026-09-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-window-modal-look-strategy.md`
  summary: Lenovo Windows/Linux title-bar + multi-monitor + Audio Settings smoke still open.
  evidence: Mac smoke done 2026-09-30; hardware checklist remains in guide + Design Notes.
- source_spec: `_bmad-output/implementation-artifacts/spec-window-modal-look-strategy.md`
  summary: Smoke follow-ups (Audio From vs Input desync/Larsen, first-run None default, modal layout polish, About Montserrat, combo dismiss on native title bar) await product decisions before a correctifs pass.
  evidence: Annotated guide `guide-smoke-window-modal-look.md` (2026-09-30); do not auto-patch until Guillaume answers chat questions.

## Deferred from: review of spec-matrix-modal-layout-polish.md (2026-09-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-matrix-modal-layout-polish.md`
  summary: Shared Matrix modal layout helpers (inset, measured height, centred buttons, title caps) have no automated GUI observer.
  evidence: CONVENTIONS forbid paint/component unit tests; Verification routes layout to Standalone smoke; DeviceSetup and MatrixModalCopy tests cover copy only.
- source_spec: `_bmad-output/implementation-artifacts/spec-matrix-modal-layout-polish.md`
  summary: Patch name mismatch `valueRows` wiring is unobserved by automated tests.
  evidence: Core reconciler tests stub the picker; observing Internal/Filename columns needs the Matrix confirm UI path (smoke).
- source_spec: `_bmad-output/implementation-artifacts/spec-matrix-modal-layout-polish.md`
  summary: About body Montserrat switch has no automated font observer.
  evidence: No AboutPanel tests; CONVENTIONS + smoke checklist own About paint fonts.

## Deferred from: oneshot review of spec-computer-patches-combo-reselect-reclaim-focus.md (2026-10-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-computer-patches-combo-reselect-reclaim-focus.md`
  summary: No automated test for PopupMenuBase same-id → Computer Patches onSameIdReselected → kHeaderClick wiring.
  evidence: CONVENTIONS discourage GUI popup unit tests; Core reclaim covered by HeaderClick tests; verify via Standalone UAT (Internal nav → reopen combo → reselect same .syx).

## Deferred from: review of spec-internal-patches-prev-next-oscillation.md (2026-10-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-internal-patches-prev-next-oscillation.md`
  summary: PendingDeviceLoad::priorCoordinates is still written but unused after KEEP_DISPLAYED dump-fail stopped restoring coords.
  evidence: beginPendingDeviceLoad still assigns the field; failPendingDeviceLoad no longer reads it — dead API leftover, cleanup without behavior change.
- source_spec: `_bmad-output/implementation-artifacts/spec-internal-patches-prev-next-oscillation.md`
  summary: Internal header / same-bank reclaim still cancels Computer select settle only, not full cancelPendingComputerPatchesWork, so an unsettled Computer button-nav selection can remain.
  evidence: Intent froze abort-on-claim for Internal Prev/Next; HeaderClick reload path is adjacent and still uses abandonPendingComputerSelectSettle + raw debouncer cancel.

## Deferred from: code review of spec-internal-patches-prev-next-oscillation.md (2026-10-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-internal-patches-prev-next-oscillation.md`
  summary: Sibling done stories (v1-1 unsaved navigation, v1-2 ports) still document dump-fail coordinate rollback after KEEP_DISPLAYED flipped the product contract.
  evidence: Blind Hunter on commit 9c61f646; annotate or supersede those stories outside this bugfix delivery.

## Deferred from: oneshot review of spec-standalone-settings-shortcut-focus.md (2026-10-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-settings-shortcut-focus.md`
  summary: Closing Settings/About/Audio-MIDI/Device Setup (EPROM prompt) does not restore editor keyboard focus, so chrome shortcuts can beep again until a content click. Overlay early-return in `requestEditorKeyboardFocusIfNeeded` correctly skips steal while open but does not reschedule after hide.
  evidence: Pre-existing sibling of the launch-focus bug; close paths only hide overlays. Prove by open Settings → Esc/close → Cmd+, without clicking content; or first-run Device Setup → dismiss → Cmd+, without content click.

## Deferred from: code review of spec-standalone-settings-shortcut-focus.md (2026-10-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-settings-shortcut-focus.md`
  summary: No automated check that standalone show/attach grants editor keyboard focus (or that chrome shortcuts work without a prior content click).
  evidence: Verification Gap; `EditorChromeShortcutTests` only classify keys; no PluginEditor peer/focus harness; keep manual Standalone smoke.

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-settings-shortcut-focus.md`
  summary: No automated check that a visible escape-blocking overlay aborts the async editor focus grab (first-run Device Setup race).
  evidence: Verification Gap; same GUI/manual-smoke convention.

## Deferred from: oneshot review of spec-combobox-dismiss-title-bar-click.md (2026-10-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-combobox-dismiss-title-bar-click.md`
  summary: Outside-popup left-press dismiss also closes the menu when clicking another application, not only this window's title bar / host chrome.
  evidence: Blind Hunter; product may later want a peer-bounds gate if cross-app dismiss feels too aggressive.
- source_spec: `_bmad-output/implementation-artifacts/spec-combobox-dismiss-title-bar-click.md`
  summary: No automated coverage or injectable seam for OS-level outside-press chrome dismiss.
  evidence: Verification Gap; GUI/OS poll is manual-smoke territory (standalone title bar + hosted chrome).

## Deferred from: code review of spec-combobox-dismiss-title-bar-click.md (2026-10-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-combobox-dismiss-title-bar-click.md`
  summary: Reconfirmed — no automated check that an armed modal popup dismisses on outside / chrome left-press (or that a missing `arm()` after `enterModalState` fails).
  evidence: Verification Gap layer; still no Tests/ hits for watcher symbols; injectable OS-button seam remains out of oneshot scope; manual smoke is the gate.

## Deferred from: review of spec-audio-safety-scene.md (2026-10-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-safety-scene.md`
  summary: First-run Input None device setup is not exercised in Matrix-Control_Tests (StandaloneAudioInputRouterStubs always returns false).
  evidence: Verification Gap; stubs by design (no StandalonePluginHolder / real ADM). Manual cold-start smoke remains the gate.

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-safety-scene.md`
  summary: Editor catalog refresh clear-to-None path is not unit-tested beyond pure SceneAudioSafety helpers (GUI out of test target).
  evidence: Verification Gap; no Tests/ coverage of applyAudioCatalogToHeader / refreshAudioFromCombo; residual risk is manual Larsen smoke.

## Deferred from: smoke follow-up audio safety scene (2026-10-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-safety-scene.md`
  summary: GETTING STARTED multi-step wizard (absorbs Device Setup one-shot): steps 0 intro → 1 UI Scale/Skin → 2 Synth MIDI/DEVICE/EPROM → 3 Keyboard (Standalone combo / plugin informative) → 4 Audio (Standalone only); per-step flags + Settings UI block (SHOW WHEN INCOMPLETE / NEVER AT LAUNCH + RUN SETUP AGAIN); Settings User Interface also exposes UI SCALE + SKIN. Product SSOT: Documentation/Devs/Plans/2026/10/2026-10-08-Getting-Started-Wizard-Decisions.md. Tracked as Epic GS stories — not a single mega-modal.
  evidence: Smoke 2026-10-02 deferred First-run; Correct Course 2026-10-08 superseded vague First-run / Device Setup-only scope; UltraWide Scale remains STEP 1, not a overloaded one-shot modal.

## Deferred from: review of spec-audio-device-profiles.md (2026-10-02)

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-device-profiles.md`
  summary: Missing-device None policy still keys off persisted audioSetup XML (and legacy single-name attrs); dual-clear / Output-only fallback / empty catalog edges lack Core unit coverage beyond shouldForce helpers.
  evidence: Pre-profiles scene-safety paths in the same working tree; ADM/stub barrier; smoke checklist rows remain the gate until pure setup-mutation helpers are extracted.
- source_spec: `_bmad-output/implementation-artifacts/spec-audio-device-profiles.md`
  summary: Audio Settings profile capture/restore sequencing is only covered by pure Core helpers + manual smoke, not a non-GUI orchestration test.
  evidence: AudioMidiSettingsWindow is outside Matrix-Control_Tests; guide-smoke profiles bullets are the intended verification.
- source_spec: `_bmad-output/implementation-artifacts/spec-audio-device-profiles.md`
  summary: Catalog Input label prefers inputDeviceName and preferred-after-inquiry processor early-return lack call-site unit tests.
  evidence: Helper-level SceneAudioSafety / preference tests pass; processor/router harness absent; safety smoke covers product risk.

## Deferred from: code review of spec-audio-device-profiles.md (2026-10-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-device-profiles.md`
  summary: Standalone `restoreMidiPortsForHost` is now soft-first plus deferred retries (hard APVTS align only on last attempt); no PluginProcessor harness asserts that sequence.
  evidence: Verification Gap; `MidiPortStateCoherenceTests` stay on helpers; Decision 10 implemented in PluginProcessorMidiPorts; smoke MIDI retry is the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-audio-device-profiles.md`
  summary: Dual-clear / Output-only fallback can leave OS speakers when combined Input+Output None apply fails.
  evidence: Reconfirmed scene-safety residual in `applyClearedEndpoints`; already deferred 2026-10-02.
- source_spec: `_bmad-output/implementation-artifacts/spec-audio-device-profiles.md`
  summary: `clearEndpointToNone` returns false when name and bits are already empty, so lingering `useDefaultInputChannels` / `useDefaultOutputChannels` may not be cleared.
  evidence: Reconfirmed; missing-device clears with a persisted name still set the flags; everyday path is named-endpoint wipe.
- source_spec: `_bmad-output/implementation-artifacts/spec-audio-device-profiles.md`
  summary: Legacy `audioDeviceName` XML parse and Audio Settings capture/restore sequencing are not unit-tested beyond pure helpers.
  evidence: Reconfirmed ADM/stub + GUI-out-of-tests; smoke checklist remains the gate.

## Deferred from: review of spec-settings-tabs-shell.md (2026-10-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-tabs-shell.md`
  summary: PATCH MUTATOR tab label may clip at 50% UI Scale in the 148 px rail.
  evidence: maybe-false; would be settled by measuring PT Sans Narrow at 50% against scaled rail width, or a live smoke screenshot. **Update 2026-10-04 evening review:** Guillaume visual smoke succeeded — treat as settled unless a later scale/font change reopens it.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-tabs-shell.md`
  summary: Selected-tab highlight fill is not asserted; UI Scale tests only pin integer rule and column metrics.
  evidence: Paint-only TabButton fill; unit suite does not construct SettingsTabRail. Close if a selected-fill token is later shared with the rail.

## Deferred from: code review of spec-settings-tabs-shell.md (2026-10-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-tabs-shell.md`
  summary: Last-tab write/restore at `PluginEditor::openSettingsWindow` is only covered via `SettingsShellMetrics` helpers on a bare ValueTree, not the real open/callback path.
  evidence: Project unit suite does not construct PluginEditor/SettingsWindow; smoke validated reopen. Close only if a tiny pure orchestrator is extracted later.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-tabs-shell.md`
  summary: Active Settings page visibility and plugin DEVICE latency-above-EPROM layout are not unit-tested on SettingsPanel.
  evidence: Needs skin/widgets; outside GUI-out-of-unit-suite policy. Product check remains smoke.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-tabs-shell.md`
  summary: Selected-tab fill still not asserted (reconfirmed after polish to black title-band fill).
  evidence: Same paint-only gap as earlier defer; rename of misleading "highlight" test title tracked separately as a patch.


## Deferred from: review of spec-settings-audio-tab.md (2026-10-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-tab.md`
  summary: Settings AUDIO still calls scanForDevices() on every refresh path; may stall UI or disturb drivers under frequent ChangeListener churn.
  evidence: Needs driver/smoke timing before caching; old JUCE selector also rescanned.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-tab.md`
  summary: Core showAudioMidiSettingsDialog / handler set-clear APIs remain as no-ops after Audio/MIDI overlay cutover.
  evidence: Harmless leftover; broader Core cleanup is outside this delivery's Settings door cut.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-tab.md`
  summary: headerAudioProductCopy only asserts display-name constants, not logo menu item kinds excluding Audio/MIDI.
  evidence: CONVENTIONS avoid GUI component tests; shortcut rejection already covers Cmd/Ctrl+Alt+,; menu structure stays smoke/manual.

## Deferred from: code review of spec-settings-audio-tab.md (2026-10-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-tab.md`
  summary: User manual still documents Audio/MIDI door, AUDIO FROM, Alt/Option+logo, and Cmd/Ctrl+Alt+, shortcuts.
  evidence: Cutover is complete in code; Documentation/Users/manuel-utilisateur.md is a separate docs pass outside this delivery.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-tab.md`
  summary: headerAudioProductCopy only asserts display-name constants, not logo menu item kinds excluding Audio/MIDI (reconfirmed).
  evidence: Already deferred 2026-10-04; shortcut rejection covers Cmd/Ctrl+Alt+,; menu structure stays smoke/manual.

## Deferred from: review of spec-settings-midi-tab-header-monitoring.md (2026-10-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-midi-tab-header-monitoring.md`
  summary: Contextual-help inventory markdown still lists pre-cutover header MIDI FROM/TO combo help strings.
  evidence: Product copy in PluginDisplayNames.h already updated; inventory doc sync is a separate docs pass.

## Deferred from: review of spec-settings-audio-channel-pair-combos.md (2026-10-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-channel-pair-combos.md`
  summary: INPUT/OUTPUT CHANNELS combos rebuild without ComboBoxLiveRefresh while a popup is open.
  evidence: SYNTH FROM already uses live-refresh; channel lists change less often mid-popup; mirror that path if hotplug-during-menu becomes noisy.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-channel-pair-combos.md`
  summary: Stereo pair helpers still live under the RadioButtonGroupLayout name/path after the widget was deleted.
  evidence: Rename is a mechanical cleanup across Settings, AudioDeviceSetupSync, and tests; not required for combo behaviour.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-channel-pair-combos.md`
  summary: Older Settings/AUDIO plans still describe wrapping RadioButtonGroup as the channel UI.
  evidence: Code and channel-combo spec supersede; docs pass outside this delivery.

## Deferred from: code review of spec-settings-audio-channel-pair-combos.md (2026-10-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-channel-pair-combos.md`
  summary: SettingsTabsShellTests assert `kTallestPageRows == 11` and padded-height identity only — they do not prove AUDIO page content still fits the shell budget if rows are re-added while the constant stays 11.
  evidence: Verification Gap; live SettingsAudioPage layout fit remains Standalone/manual.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-channel-pair-combos.md`
  summary: Header monitoring label widths still carry an in-source “truncation TBD” note after the −8 trial.
  evidence: Blind Hunter; prior header polish; measure/clip/tooltip follow-up outside this pass.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-channel-pair-combos.md`
  summary: `kCartoucheClusterNudgeX` is scaled directly from DesignPanels in HeaderPanel::resized instead of flowing through HeaderPanelDimensions / DimensionFactory like sibling cartouche tokens.
  evidence: Blind Hunter; behaviour correct; SSOT path incomplete for future token edits.

## Deferred from: oneshot review of spec-settings-audio-combo-uppercase-cartouche-gap.md (2026-10-06)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-combo-uppercase-cartouche-gap.md`
  summary: No automated test for driver type resolve-by-id or orphan device apply keeping original-case live setup names.
  evidence: GUI message-thread AudioDeviceManager harness is heavier than this visual polish pass; smoke Settings AUDIO manually.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-audio-combo-uppercase-cartouche-gap.md`
  summary: Widening EDIT/MIDI/AUDIO cartouche gaps by 12 design px may need a quick logo-side layout smoke at 50% UI Scale.
  evidence: HeaderPanelLayout clamps cluster start; visual check not automated in this change set.

## Deferred from: review of spec-hardware-latency-slider-monochrome.md (2026-10-06)

- source_spec: `_bmad-output/implementation-artifacts/spec-hardware-latency-slider-monochrome.md`
  summary: No automated test that SettingsPanel HARDWARE LATENCY create/refresh call sites use sliderLookButtonLikeFromSkin (vs green sliderLookFromSkin).
  evidence: Verification Gap; colour unit tests pin chart + Skin/look mapping; SettingsPanel GUI wiring left to manual plugin Settings DEVICE smoke.

## Deferred from: code review of spec-hardware-latency-slider-monochrome.md (2026-10-06)

- source_spec: `_bmad-output/implementation-artifacts/spec-hardware-latency-slider-monochrome.md`
  summary: Reaffirmed — no automated test that SettingsPanel HARDWARE LATENCY create/refresh use sliderLookButtonLikeFromSkin (vs green default).
  evidence: Code review Verification Gap; same defer as prior build triage; manual plugin Settings DEVICE smoke remains the gate.

## Deferred from: review of spec-settings-shortcut-focus-intermittent.md (2026-10-06)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-shortcut-focus-intermittent.md`
  summary: Already-showing editor that loses OS/host keyboard focus without a hide→show cycle still has no reactivation path for chrome shortcuts.
  evidence: Blind Hunter; frozen Approach covers show + overlay hide only; mid-session host focus steal is a sibling beyond this ticket.

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-shortcut-focus-intermittent.md`
  summary: If grabKeyboardFocus() returns false while the editor is showing, there is still no show-gated retry — cold or post-overlay Cmd/Ctrl+, could still beep.
  evidence: Edge Case Hunter (maybe-false / unverified medium); settle by reproducing grab failure on a real peer then measuring whether a single false-return retry helps without looping.

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-shortcut-focus-intermittent.md`
  summary: No automated check that attach / show schedules editor keyboard focus so chrome shortcuts work without a content click (Standalone or hosted).
  evidence: Verification Gap; EditorChromeShortcutTests classify KeyPress only; peer/focus stays manual smoke per frozen Never + human Matrix Test Audit choice.

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-shortcut-focus-intermittent.md`
  summary: No automated check that overlay hide paths restore editor keyboard focus for chrome shortcuts without a content click.
  evidence: Verification Gap; same manual-smoke policy; closeSettingsWindow and sibling closes are the only hide sites for isEscapeBlockedByOverlay members.

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-shortcut-focus-intermittent.md`
  summary: Spec Verification command running EditorChromeShortcut tests does not observe focus acquisition/restore regressions.
  evidence: Verification Gap; classifier green while deleting all requestEditorKeyboardFocusIfNeeded call sites would still pass those tests; treat manual smoke as the real gate.

## Deferred from: oneshot review of spec-panic-note-off-spray.md (2026-10-06)

- source_spec: `_bmad-output/implementation-artifacts/spec-panic-note-off-spray.md`
  summary: Older done specs still describe Panic as CC-only and list full Note Off spray as out of scope.
  evidence: Blind Hunter; sibling docs (`spec-device-unresponsive-presence-sysex-brake`, `spec-bug-midi-01-residual-panic-alert`) are historical; refresh only if someone revisits those artifacts.

## Deferred from: oneshot review of spec-synth-from-audio-input-persistence.md (2026-10-06)

- source_spec: `_bmad-output/implementation-artifacts/spec-synth-from-audio-input-persistence.md`
  summary: Empty-catalog defer cannot tell cold-start (Scarlett not open yet) from a lasting Input None / zero-channel open, so a saved SYNTH FROM id may stay in APVTS until a later non-empty catalog sync.
  evidence: Blind Hunter; clearing on empty current identity would re-break launch persistence before profile restore; needs a settled-enumeration signal or an explicit Input-None clear path.

- source_spec: `_bmad-output/implementation-artifacts/spec-synth-from-audio-input-persistence.md`
  summary: If active input channels appear without an AudioDeviceManager change notification after HeaderRefreshTimer stops empty retries, deferred SYNTH FROM sync might not re-run.
  evidence: Blind Hunter maybe-false (unverified medium); settle with a live harness that fills the catalog without a change broadcast after 60 empty timer ticks.

## Deferred from: review of spec-standalone-high-sample-rate-silence.md (2026-10-07)

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-high-sample-rate-silence.md`
  summary: If CoreAudio reports a successful open at 176.4/192 kHz with a matching live rate but PLAY TEST TONE stays silent, buffer fallback does not keep retrying.
  evidence: Blind Hunter; would need an audible probe or driver-level health check beyond setAudioDeviceSetup + getCurrentSampleRate.

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-high-sample-rate-silence.md`
  summary: Buffer try-order is taken from the device before the new sample rate (and before new endpoints settle), so high-rate-only sizes may be missing from the first try list.
  evidence: Blind Hunter + Edge Case Hunter; CoreAudio often shares one buffer list across rates; settle with a Scarlett open that exposes different sizes only after the high rate sticks.

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-high-sample-rate-silence.md`
  summary: No automated test executes tryApplySetupWithBufferFallback or applySetupFromUi snap-back against AudioDeviceManager.
  evidence: Verification Gap; Core policy helpers are covered; adding a device-manager fake is outside current Settings AUDIO test practice — Scarlett smoke is the AC gate.

## Deferred from: code review of spec-synth-from-audio-input-persistence.md + spec-standalone-high-sample-rate-silence.md (2026-10-07)

- source_spec: `_bmad-output/implementation-artifacts/spec-synth-from-audio-input-persistence.md`
  summary: No unit/integration test asserts that `applyAvailableAudioDeviceProfileAtLaunch` leaves a non-empty APVTS `audioFromSourceId` intact after a successful profile open (re-adding the wipe would stay green).
  evidence: Verification Gap; launch path needs StandalonePluginHolder / device-manager harness; Scarlett relaunch smoke remains the product gate.

- source_spec: `_bmad-output/implementation-artifacts/spec-synth-from-audio-input-persistence.md`
  summary: Editor paths that honor `shouldDefer` (`applyAudioCatalogToSettings` / `applyAudioCatalogSelectionOnly`) are not covered by tests — only the pure `decideAudioFromSelectionSync` decision is.
  evidence: Verification Gap; GUI glue without existing harness; same relaunch / catalog-settle smoke as the persistence fix.

## Deferred from: review of spec-gs-1-settings-ui-scale-skin-getting-started-block.md (2026-10-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-gs-1-settings-ui-scale-skin-getting-started-block.md`
  summary: Production Getting Started auto-open load/write via the real Matrix-Control-GettingStarted PropertiesFile (openStore) is not unit-tested.
  evidence: Verification Gap; injected PropertiesFile& round-trip is covered; isolating Application Support openStore needs a DI surface beyond this story.

- source_spec: `_bmad-output/implementation-artifacts/spec-gs-1-settings-ui-scale-skin-getting-started-block.md`
  summary: Settings User Interface row order and RUN SETUP AGAIN placement are not asserted via live SettingsPanel layout bounds.
  evidence: Verification Gap; repo unit-test convention leaves Settings layout to human smoke; copy/contract tests only pin display strings.

- source_spec: `_bmad-output/implementation-artifacts/spec-gs-1-settings-ui-scale-skin-getting-started-block.md`
  summary: Settings Scale/Skin apply/restore wiring through PluginEditor is not executed by automated tests.
  evidence: Verification Gap; Core ID helpers and machine combo persist are covered; editor glue needs a Settings harness or manual Settings↔logo smoke.

- source_spec: `_bmad-output/implementation-artifacts/spec-gs-1-settings-ui-scale-skin-getting-started-block.md`
  summary: Logo menu Scale/Skin item construction is not observed by unit tests (only HeaderPanel section copy strings).
  evidence: Verification Gap; HeaderLogoPopupMenu is outside current Tests/ linkage; deleting logo columns would not fail the suite.

## Deferred from: code review of spec-gs-1-settings-ui-scale-skin-getting-started-block.md (2026-10-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-gs-1-settings-ui-scale-skin-getting-started-block.md`
  summary: Reconfirmed — production Getting Started auto-open load/write via real Matrix-Control-GettingStarted PropertiesFile (openStore) is not unit-tested.
  evidence: Code review Verification Gap; same as build-review deferral above.
- source_spec: `_bmad-output/implementation-artifacts/spec-gs-1-settings-ui-scale-skin-getting-started-block.md`
  summary: Reconfirmed — Settings User Interface row order and RUN SETUP AGAIN placement not asserted via live layout bounds.
  evidence: Code review Verification Gap; same as build-review deferral above.
- source_spec: `_bmad-output/implementation-artifacts/spec-gs-1-settings-ui-scale-skin-getting-started-block.md`
  summary: Reconfirmed — Settings Scale/Skin apply/restore wiring through PluginEditor is not executed by automated tests.
  evidence: Code review Verification Gap; same as build-review deferral above.
- source_spec: `_bmad-output/implementation-artifacts/spec-gs-1-settings-ui-scale-skin-getting-started-block.md`
  summary: Reconfirmed — Logo menu Scale/Skin item construction is not observed by unit tests (only section copy strings).
  evidence: Code review Verification Gap; same as build-review deferral above.

## Deferred from: build review of spec-gs-2-getting-started-wizard-shell-and-navigation.md (2026-10-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-gs-2-getting-started-wizard-shell-and-navigation.md`
  summary: Getting Started wizard overlay lifecycle (open from Settings, Escape / outside dismiss, peer mutual exclusion) has no automated PluginEditor harness coverage.
  evidence: Verification Gap; Flow/metrics contract tests match project GUI unit-test convention; interactive in-editor smoke still recommended.
- source_spec: `_bmad-output/implementation-artifacts/spec-gs-2-getting-started-wizard-shell-and-navigation.md`
  summary: Product companion ui-copy.md still shows em dashes / spaced colons while PluginDisplayNames freezes ASCII forms required by the display-string rule.
  evidence: ASCII display SSOT wins for painted strings; syncing the companion markdown is a doc follow-up, not a runtime defect.

## Deferred from: code review of spec-gs-2-getting-started-wizard-shell-and-navigation.md (2026-10-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-gs-2-getting-started-wizard-shell-and-navigation.md`
  summary: GS-1 implementation artifact still documents RUN SETUP AGAIN → runSetupAgainNoOp after GS-2 removed that API and rewired Settings to open the wizard.
  evidence: Blind Hunter; sibling-spec doc drift only — production onClick uses GettingStartedWizard::runSetupAgain.
- source_spec: `_bmad-output/implementation-artifacts/spec-gs-2-getting-started-wizard-shell-and-navigation.md`
  summary: Reconfirmed/extended — Settings RUN SETUP AGAIN onClick is not fired by unit tests (Flow collaborator only); overlay Escape / outside / peer exclusion remain smoke-only.
  evidence: Verification Gap + Blind Hunter; same PluginEditor harness absence as build-review deferral.
- source_spec: `_bmad-output/implementation-artifacts/spec-gs-2-getting-started-wizard-shell-and-navigation.md`
  summary: Reconfirmed — ui-copy.md typographic dashes vs ASCII PluginDisplayNames.
  evidence: Code review Blind Hunter; runtime ASCII SSOT unchanged.

## Deferred from: code review of spec-gs-3-getting-started-steps-flags-plugin-standalone.md (2026-10-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-gs-3-getting-started-steps-flags-plugin-standalone.md`
  summary: Null AudioDeviceManager at Getting Started wizard bind can leave digeste Audio combos empty until reopen.
  evidence: Edge Case Hunter maybe-false — StandalonePluginHolder timing at editor-ready auto-open not settled from diff alone.
- source_spec: `_bmad-output/implementation-artifacts/spec-gs-3-getting-started-steps-flags-plugin-standalone.md`
  summary: ExportMatrixModals Getting Started frames open with empty HostBindings (no ports / DEVICE / digeste audio).
  evidence: Blind Hunter — tooling export pack gap, not the product onboarding path.

## Deferred from: oneshot review of spec-getting-started-intro-copy.md (2026-10-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-getting-started-intro-copy.md`
  summary: Done GS-2 artifact still lists intro body budget 110 / dialog height 238 after the three-paragraph intro metrics bump.
  evidence: Historical done-spec geometry summary drift only; runtime uses GettingStartedWizardMetrics.
- source_spec: `_bmad-output/implementation-artifacts/spec-getting-started-intro-copy.md`
  summary: Decisions plan archive §6 still quotes the pre-framing single-paragraph intro; ui-copy.md is the live frozen companion.
  evidence: Intentionally left archive unchanged; ui-copy provenance note now states supersession.
- source_spec: `_bmad-output/implementation-artifacts/spec-getting-started-intro-copy.md`
  summary: No automated assert that Getting Started stays on skinBlack_ when product skin is Cream.
  evidence: Policy lives at PluginEditor bind sites + darkPanelLabelLook; PluginEditor harness out of unit-test style.

## Deferred from: oneshot review of spec-getting-started-audio-parity.md (2026-10-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-getting-started-audio-parity.md`
  summary: Embedded Settings AUDIO page in Getting Started STEP 4 does not register contextual help the way Settings does.
  evidence: Blind Hunter — other wizard steps also lack Settings ContextualHelpBinder; footer CH parity deferred.

## Deferred from: code review of SPEC.md (epic GS, 2026-10-09)

- source_spec: `_bmad-output/specs/spec-getting-started/SPEC.md`
  summary: Escape / outside-click dismiss of GETTING STARTED does not advance Configure-later arm (unlike CONFIGURE LATER); no automated assert on that dismiss path.
  evidence: Verification Gap — GUI keyPressed / outside hit-test; NavButton closeSemanticsAreDismissOnly already covers button vocabulary.
- source_spec: `_bmad-output/specs/spec-getting-started/SPEC.md`
  summary: STEP 4 Finish with null SettingsAudioPage when AudioDeviceManager is null could mark Audio done without setup UI.
  evidence: Edge Case Hunter maybe-false; overlaps GS-3 null AudioDeviceManager deferral.

## Deferred from: oneshot review of spec-windows-msvc-six-warnings.md (2026-09-22)

- source_spec: `_bmad-output/implementation-artifacts/spec-windows-msvc-six-warnings.md`
  summary: NumberBox and Slider edit-field TextEditor helpers remain near-duplicates; a shared helper would prevent twin shadowing patches.
  evidence: Pre-existing duplication; this change only renamed locals in both copies.

- source_spec: `_bmad-output/implementation-artifacts/spec-windows-msvc-six-warnings.md`
  summary: No unit test covers getWidgetTypeString default/unknown return contract.
  evidence: GUI factory string helper; project unit tests stay on Core; regression risk is low with exhaustive enum switch.

## Deferred from: review of spec-modal-action-footer-separator.md (2026-10-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-modal-action-footer-separator.md`
  summary: bandHeightOverride is ignored when extraBandHeight > 0, so control-band Matrix dialogs cannot yet reserve an action-footer separator band the same way.
  evidence: Intentional intro-only pilot; needed when extending the rule above buttons on steps/dialogs that already place controls in the band.

## Deferred from: Build — standalone window quit and placement (2026-10-09)

- source_spec: none
  summary: ~~Double-click native title bar recentres the standalone window on Windows and Linux (and optionally unify with macOS if OS zoom is not enough).~~ **Resolved 2026-10-12**: `spec-title-bar-double-click-recenter.md` (Windows HWND hook + macOS `windowShouldZoom:toFrame:` override + Linux title-bar strip poll; all three OS).
  evidence: Shipped in `_bmad-output/implementation-artifacts/spec-title-bar-double-click-recenter.md` (Lot 3 from the 2026-10-09 Standalone quit/placement Build split).

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-quit-and-window-placement.md`
  summary: Linux Standalone Alt+F4 is not explicitly routed through closeButtonPressed / systemRequestedQuit (Windows-only handler in this lot).
  evidence: Review Edge Case Hunter; frozen intent scoped this ship to Windows; Linux may still rely on WM-equivalent close paths.

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-quit-and-window-placement.md`
  summary: No automated harness asserts FilterWindow keyPressed→closeButtonPressed or fitWindowToContent→ensure call-site adoption.
  evidence: Verification Gap Reviewer; helper-boundary and CloseGate tests cover matrix math/gate; end-to-end remains Manual UAT.

## Deferred from: code review of spec-standalone-quit-and-window-placement.md (2026-10-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-standalone-quit-and-window-placement.md`
  summary: No Displays::Listener (or equivalent) re-runs title-bar on-screen ensure after display disconnect / topology change; launch-only matrix leaves a window on removed-monitor coordinates without recovery in this lot.
  evidence: Blind Hunter; out of frozen launch placement scope; revisit if monitor-hotplug recovery becomes a product need.

## Deferred from: review of spec-header-matrix-modulation-contextual-help.md (2026-10-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-header-matrix-modulation-contextual-help.md`
  summary: Bus-number label mouse intercept + listener forward path has no automated GUI test; Core MatrixModBusReorderService tests do not cover ModulationBusCell.
  evidence: Verification Gap — project unit tests stay off GUI components; Standalone UAT (hover + drag past threshold) is the gate for this path.
- source_spec: `_bmad-output/implementation-artifacts/spec-header-matrix-modulation-contextual-help.md`
  summary: Wave 1 Header badge hit areas and new ContextualHelpBinder binds have no CI observer beyond human UAT.
  evidence: Verification Gap — ContextualHelpOverlayTests cover overlay helpers/Mutator constants only; Header/Matrix binder registration is out of Core unit-test style for this wave.

## Deferred from: code review of spec-header-matrix-modulation-contextual-help.md (2026-10-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-header-matrix-modulation-contextual-help.md`
  summary: Reconfirmed — bus-number label mouse/reorder path still has no automated GUI observer (post-smoke copy review).
  evidence: Same Verification Gap disposition as 2026-10-09; Core reorder suites still do not drive ModulationBusCell.
- source_spec: `_bmad-output/implementation-artifacts/spec-header-matrix-modulation-contextual-help.md`
  summary: Reconfirmed — Wave 1 Header/Matrix HELP binds and badge hit areas still lack CI coverage beyond human UAT.
  evidence: Same Verification Gap disposition as 2026-10-09; binder registration remains outside Core unit-test style.

## Deferred from: oneshot review of spec-patch-mutator-labels-contextual-help.md (2026-10-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-labels-contextual-help.md`
  summary: When PITCH is disabled (Compare or no mutable audible DCO), pitchLabel_/pitchComboBox_ use setEnabled(false), so JUCE may not deliver mouse enter and footer help stays unavailable on that row.
  evidence: Pre-existing enablement path in refreshPitchControlEnabled; parent Mutator help Always asked for help on disabled controls; fixing needs hittable-when-disabled policy beyond this three-bind oneshot.

## Deferred from: review of spec-combo-popup-auto-width.md (2026-10-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-combo-popup-auto-width.md`
  summary: No Component-level test that ScrollablePopupMenu applies content-sized width when the flag is on.
  evidence: Matrix-Control_Tests does not link ComboBox/ScrollablePopupMenu; pure helper tests cover resolve math; Linux Settings manual check remains the practical gate.

- source_spec: `_bmad-output/implementation-artifacts/spec-combo-popup-auto-width.md`
  summary: No automated test for PopupMenuPositioner grow-left (alignRightEdges) placement.
  evidence: Same GUI geometry boundary; Spec lists near-right-edge placement under manual verify.

- source_spec: `_bmad-output/implementation-artifacts/spec-combo-popup-auto-width.md`
  summary: No automated assertion that only the six Settings device/port combos enable content-sized popup width.
  evidence: Settings pages are outside the unit-test target; opt-in is a few call sites verified by code review + manual spot-check of a non-flagged combo.

## Deferred from: code review of spec-combo-popup-auto-width.md (2026-10-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-combo-popup-auto-width.md`
  summary: Reconfirmed — no Component-level test that ScrollablePopupMenu applies content-sized width when the flag is on.
  evidence: Same Verification Gap disposition as 2026-10-11; Matrix-Control_Tests still does not link ComboBox/ScrollablePopupMenu.

- source_spec: `_bmad-output/implementation-artifacts/spec-combo-popup-auto-width.md`
  summary: Reconfirmed — no automated test for PopupMenuPositioner grow-left / lock-left placement.
  evidence: Same GUI geometry boundary as 2026-10-11; manual Linux Settings check remains the practical gate.

- source_spec: `_bmad-output/implementation-artifacts/spec-combo-popup-auto-width.md`
  summary: Reconfirmed — no automated assertion that only the six Settings device/port combos enable content-sized popup width.
  evidence: Same Settings construction gap as 2026-10-11; outside unit-test norms.

- source_spec: `_bmad-output/implementation-artifacts/spec-combo-popup-auto-width.md`
  summary: PopupMenuRenderer ellipsis call site (fitWithAsciiEllipsis) has no automated proof.
  evidence: Paint/renderer paths are not linked into Matrix-Control_Tests; a TextFitHelpers unit test would not prove the renderer wiring.

## Deferred from: review of spec-linux-syx-drag-drop.md (2026-10-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-linux-syx-drag-drop.md`
  summary: No automated test that PluginEditor text-drag overrides forward into filesDropped / fileDrag* (only DropPathParse helper is unit-tested).
  evidence: Project policy keeps unit tests off GUI; Manual Standalone smoke is the intended covering check for the Linux text/`file://` bridge.

## Deferred from: code review of spec-linux-syx-drag-drop.md (2026-10-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-linux-syx-drag-drop.md`
  summary: Reconfirmed — no automated test that PluginEditor text-drag overrides forward into filesDropped / fileDrag* (only DropPathParse helper is unit-tested).
  evidence: Verification Gap; project policy keeps unit tests off GUI; Manual Standalone smoke remains the covering check for the Linux text/`file://` bridge.

## Deferred from: oneshot review of spec-linux-combobox-popup-position.md (2026-10-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-linux-combobox-popup-position.md`
  summary: PopupMenuPositioner still only right-edge adjusts X and Auto-flips Y when below would clip; wide/tall menus near the opposite host edges can still open partially outside the editor peer.
  evidence: Pre-existing clamp policy unchanged by local-space fix; Blind Hunter; would need full host-bounds clamp for left/top (and forced Above/Below).
- source_spec: `_bmad-output/implementation-artifacts/spec-linux-combobox-popup-position.md`
  summary: No automated regression test for PopupMenuPositioner local-coordinate placement (Matrix-Control_Tests does not link GUI widgets).
  evidence: Blind Hunter; alternative gate is Bitwig VST3 Linux + Standalone Linux manual smoke.

## Deferred from: code review of spec-linux-combobox-popup-position.md (2026-10-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-linux-combobox-popup-position.md`
  summary: Reconfirmed incomplete left/top (and forced Above/Below) host clamp — unchanged by local-space PR #29; already logged in oneshot review same date.
  evidence: Blind Hunter + Edge Case Hunter on PR #29 vs main; same pre-existing policy as prior defer.
- source_spec: `_bmad-output/implementation-artifacts/spec-linux-combobox-popup-position.md`
  summary: Reconfirmed no automated PopupMenuPositioner placement test — Matrix-Control_Tests still Core-only; already logged in oneshot review same date.
  evidence: Verification Gap Reviewer on PR #29; disposition defer matches repo GUI testing model.

## Deferred from: Build review of spec-title-bar-double-click-recenter.md (2026-10-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-title-bar-double-click-recenter.md`
  summary: Linux title-bar double-click uses a 60 Hz poller that can miss sub-frame presses and does not suppress WM maximize before recentre.
  evidence: Edge Case Hunter; Implementation Notes already document residual maximize flash; native press/release or WM action suppress would fight the compositor.
- source_spec: `_bmad-output/implementation-artifacts/spec-title-bar-double-click-recenter.md`
  summary: Linux title-bar drag strip poll treats the full top chrome width as the gesture target (window control buttons not excluded).
  evidence: Blind Hunter; excluding close/min/max hit targets needs WM-specific metrics beyond this Lot.
- source_spec: `_bmad-output/implementation-artifacts/spec-title-bar-double-click-recenter.md`
  summary: Linux double-click interval/distance is hard-coded (500 ms / 6 px), not the desktop settings.
  evidence: Blind Hunter; polish only; Manual UAT covers feel.
- source_spec: `_bmad-output/implementation-artifacts/spec-title-bar-double-click-recenter.md`
  summary: No automated test installs TitleBarDoubleClickHook or delivers a native title-bar double-click (Standalone-only .cpp not linked into Matrix-Control_Tests).
  evidence: Verification Gap Reviewer; disposition defer — Manual UAT is the covering check under Core-only unit-test policy.
- source_spec: `_bmad-output/implementation-artifacts/spec-title-bar-double-click-recenter.md`
  summary: macOS System Settings “Double-click title bar to Minimize” is outside windowShouldZoom and is not overridden.
  evidence: Blind Hunter; frozen AC targets zoom/maximize replacement; Minimize preference remains OS-owned.
- source_spec: `_bmad-output/implementation-artifacts/spec-section-module-title-contextual-help.md`
  summary: New section/module title HELP binds have no automated registration check beyond Mutator copy pins and Standalone UAT.
  evidence: Verification Gap Reviewer; disposition defer — Core-only unit-test policy; Wave 1 already declined binder hover unit tests; UAT remains the covering check.

## Deferred from: code review of spec-section-module-title-contextual-help.md (2026-10-13)

- source_spec: `_bmad-output/implementation-artifacts/spec-section-module-title-contextual-help.md`
  summary: Deepest-wins `resolveHoveredControl` (I/C/P vs ModuleHeader title after clear-refresh) has no automated check; Wave 2 makes this path load-bearing.
  evidence: Verification Gap Reviewer on adversarial code review; disposition defer — Core-only policy; same class as prior binder `resolveHoveredControl` / `applyClearIfIdle` defer; Standalone UAT covers.
- source_spec: `_bmad-output/implementation-artifacts/spec-section-module-title-contextual-help.md`
  summary: Reconfirmed — no automated registration check for new section/module title HELP binds beyond Mutator copy pins and Standalone UAT.
  evidence: Verification Gap Reviewer; already logged in Build review of same spec; Core-only policy unchanged.

## Deferred from: review of spec-remaining-contextual-help-and-footer-centre.md (2026-10-13)

- source_spec: `_bmad-output/implementation-artifacts/spec-remaining-contextual-help-and-footer-centre.md`
  summary: No automated registration check that FooterPanel binds centreHitArea_ to kCentreBand (hover path); only copy pins + Standalone UAT.
  evidence: Verification Gap Reviewer; disposition defer — CONVENTIONS §8.5 Core-only unit tests; omitting the bind still leaves CI green; UAT is the covering check.
- source_spec: `_bmad-output/implementation-artifacts/spec-remaining-contextual-help-and-footer-centre.md`
  summary: Exhaustive unbound-control audit beyond Waves 1–3 (centre band + modal HELP strip) remains unfinished.
  evidence: Blind Hunter; inventory retired the old Wave 3 deferral for modal+centre only; broader mute-zone audit still open if product wants full-GUI coverage later.

## Deferred from: code review of spec-remaining-contextual-help-and-footer-centre.md (2026-10-13)

- source_spec: `_bmad-output/implementation-artifacts/spec-remaining-contextual-help-and-footer-centre.md`
  summary: Reconfirmed — no automated registration check that FooterPanel binds centreHitArea_ to kCentreBand (hover path); only copy pins + Standalone UAT.
  evidence: Blind Hunter + Verification Gap Reviewer on adversarial code review; disposition defer — CONVENTIONS §8.5 unchanged; UAT remains the covering check.

## Deferred from: review of spec-about-orange-links-version-1-0-0-alpha-1.md (2026-10-15)

- source_spec: `_bmad-output/implementation-artifacts/spec-about-orange-links-version-1-0-0-alpha-1.md`
  summary: User manual still declares Version-Produit 0.1.2-alpha after product SSOT moved to 1.0.0-alpha.1.
  evidence: Blind Hunter; same docs drift as prior 0.2.0 / 0.3.0 bumps; intentional gap until a dedicated docs pass.
- source_spec: `_bmad-output/implementation-artifacts/spec-about-orange-links-version-1-0-0-alpha-1.md`
  summary: Tracked empty CHANGELOG.md has no 1.0.0-alpha.1 / Unreleased stub after the product version bump.
  evidence: Blind Hunter; changelog hygiene intentional gap (same class as 0.3.0 defer).
- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/1-structured-colour-substrate.md`
  summary: ModuleHeader focus text still borrows NumberBox focus text colour instead of a dedicated ModuleHeader focus key.
  evidence: Pre-existing cross-object Look borrow preserved during SkinColourId→structured migration; not introduced as new SSOT debt in story 1.
- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/1-structured-colour-substrate.md`
  summary: FooterPanel paint resolves body-panel background then fills bands with withAlpha(0.0f) (no-op).
  evidence: Pre-existing dead paint path; unrelated to colour substrate rewrite; clean up when touching FooterPanel chrome.

## Deferred from: code review of 1-structured-colour-substrate.md (2026-10-21)

- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/1-structured-colour-substrate.md`
  summary: Companion `code-map.md` Token ids row still lists flat `SkinColourId` after structured keys landed.
  evidence: Blind Hunter; disposition defer — companion doc drift; update when refreshing navigation map for stories 2+ (not a runtime defect).

## Deferred from: review of story 2 shared Looks/widgets (spec-skins-colour-model-ssot)

- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/2-shared-looks-and-control-display-widgets-off-local-colour.md`
  summary: PatchName caret paint path is Look↔Skin mapped (`caretInk`) but has no pixel/paint unit assert on the editing caret slot.
  evidence: Look/Skin expects pin the mapping; paint is a one-field pass-through. Expand with other PatchName colour work if needed.

- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/2-shared-looks-and-control-display-widgets-off-local-colour.md`
  summary: PeakIndicator off-plate fill uses full bounds while Led fills innerBounds only — shared LedLook, divergent geometry.
  evidence: Pre-existing paint geometry; colour migration did not introduce it. Unify only if a later LED/Peak visual pass requires it.

## Deferred from: code review of 3-main-chrome-and-patch-master-shared-edit-panels.md (2026-10-23)

- No automated observation that Header cartouche / Footer HELP / Footer MIDI alert / MasterOverrideBadge paint call sites adopt the new Skin/Look slots — substrate map/Look parity can stay green while paint reverts to ColourChart; CONVENTIONS forbid GUI paint unit tests; story 5 gated scan + Standalone smoke own residual path checks (reconfirms Build defer for the same gap).

## Deferred from: review of story 3 main chrome / Patch-Master-Shared panels (spec-skins-colour-model-ssot)

- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/3-main-chrome-and-patch-master-shared-edit-panels.md`
  summary: `buttonAlertLookFromSkin` still digs ColourChart Red500/Black while Footer MIDI-queue alert now uses FooterMessage Error Skin keys.
  evidence: Pre-existing LookBuilder alert look used by Header PANIC; migrating it is Look/widget CAP work overlapping story 2 leftovers / story 5 sweep, not required to close story 3 chrome ColourChart digs.

- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/3-main-chrome-and-patch-master-shared-edit-panels.md`
  summary: No automated paint-path asserts for Header cartouche, Footer HELP/MIDI badges, or MasterOverrideBadge Look fill after story 3.
  evidence: Substrate pins the new map keys and Look orange parity; CONVENTIONS forbid GUI/paint unit tests; story Verification is manual Standalone smoke; story 5 gated colour scan owns residual call-site coverage.

## Deferred from: review of story 4 dialogs / Settings / About chrome (spec-skins-colour-model-ssot)

- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/4-dialogs-wizards-settings-and-about-chrome.md`
  summary: No automated observation that Dialogs/Settings/About paint call sites adopt Skin keys after story 4.
  evidence: Substrate pins dialog/close/ReadOnly/About-reuse map keys; CONVENTIONS forbid GUI paint unit tests; story Verification is manual Standalone smoke; story 5 gated colour scan owns residual call-site coverage.

## Deferred from: code review of 4-dialogs-wizards-settings-and-about-chrome.md (2026-10-23)

- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/4-dialogs-wizards-settings-and-about-chrome.md`
  summary: Reconfirmed — migrated Dialogs/Settings/About paint call sites still not observed by unit tests after external code review.
  evidence: Same gap shape as Build defer; CONVENTIONS forbid GUI paint unit tests; story 5 gated colour scan owns residual coverage.
- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/5-gate-sweep-alpha-pass-automated-colour-scan-park-or-ship.md`
  summary: CAP-5 pytest paint checks in test_scan_gated_colours.py are source-text greps only, not executable Skin/Look colour asserts.
  evidence: Lightweight greps intentional for this gate; SkinColourSubstrateTests now covers popup disabled + alert Looks; full GUI paint unit tests remain out of CONVENTIONS policy.

## Deferred from: code review of 5-gate-sweep-alpha-pass-automated-colour-scan-park-or-ship.md (2026-10-23)

- source_spec: `_bmad-output/specs/spec-skins-colour-model-ssot/stories/5-gate-sweep-alpha-pass-automated-colour-scan-park-or-ship.md`
  summary: Reconfirmed — CAP-5 pytest paint checks remain source-text greps only (Footer / ModBus / popup / alert file substrings), not executable paint observation.
  evidence: External code review Verification Gap + Blind Hunter; already deferred in Build; CONVENTIONS forbid GUI paint unit tests; absolute Look/Skin pins are the hardening path.


- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor.md`
  summary: README / contributor docs do not yet document MATRIX_BUILD_SKIN_EDITOR, Skin Editor build, or Cursor compound launch.
  evidence: Build review deferred discoverability; V1 done criteria covered by CMake comments, launch.json, and BMad artifacts.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor.md`
  summary: check_skin_editor_packaging.py still assumes Ninja + local JUCE_DIR rather than every generator/CI shape.
  evidence: Build review; Release presets OFF are guarded by pytest; full configure audit remains a local/optional script.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor.md`
  summary: Rapid auto-push coalescing / revision gating on the thin bridge is unsettled for V1.
  evidence: Review maybe-false; settle with manual rapid-edit soak if apply storms appear.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-ui-panels.md`
  summary: SkinEditorMainComponent.cpp remains well above the ~400-line useful-file norm after panel extraction.
  evidence: Build review defer; further split of session/quit/IO glue left for a follow-up.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-ui-panels.md`
  summary: Mappings and Unbound panels each embed a near-identical askPastille modal helper.
  evidence: Build review low DRY; extract shared chooser when a third caller appears.

## Deferred from: code review (2026-10-24) — Skin Editor polish `dff5088d`

- summary: Bind by Mapped-column click can overwrite without confirm (replaces old pastille dialog).
  evidence: Intentional polish workflow; confirm step would be a product/scope change, not a correctness fix.
- summary: Undo/Redo buttons stay disabled; shortcuts only show "not implemented yet".
  evidence: Explicit placeholder for a dedicated history chantier in SkinEditorMainComponent.
- summary: Cmd/Ctrl+Z may not reach keyPressed when a combo/list/editor holds focus.
  evidence: setWantsKeyboardFocus(true) without grab/key listener; couple with Undo chantier.
- summary: Full build copies Skin Editor twice (CopyToArtefactsDir + POST_BUILD); ALL path hard-codes artefacts layout vs TARGET_BUNDLE_DIR.
  evidence: Dual path intentional for solo `--target`; unify later if a layout mismatch appears.
- summary: Windows/Linux artefacts copy does not remove_directory/replace like macOS.
  evidence: Primary authoring path is macOS; align when Windows/Linux Skin Editor packaging is exercised.
- summary: Mappings refresh() always clears selectedRow_ after bind/session refresh.
  evidence: UX annoyance, not data loss; preserve selection in a small follow-up if it bites in daily use.
- summary: Clicking a Mappings section header leaves the previous mapping row highlighted.
  evidence: Low everyday impact; clear selectedRow_ when non-mapping row is clicked if it confuses authors.
- summary: No ON-path packaging test that Skin Editor still copies into Standalone artefacts when options are ON.
  evidence: Verification Gap; OFF-graph audit exists; extend check_skin_editor_packaging when hardening packaging CI.
- summary: No unit test that Skin Editor launch normalizes restored bounds (fixed width + title-bar-on-screen).
  evidence: Verification Gap; Core StandaloneWindowPlacementTests cover helpers only; extract normalize helper when adding coverage.
- summary: No unit test that empty Palette selection cannot call setMapping with "".
  evidence: Verification Gap; UI guards exist today; Layer empty setMapping erases — worth a pin when touching bind again.

- source_spec: `_bmad-output/specs/spec-skin-editor-clean-code-cleanup/stories/1-split-skineditorchrome-monolith.md`
  summary: Extract shared private helper for duplicated count-badge width/clamp math in drawCountBadge and countBadgeWidth.
  evidence: Pre-existed identically in the SkinEditorChrome monolith; Story 1 was move-only and did not introduce the duplication.

- source_spec: `_bmad-output/specs/spec-skin-editor-clean-code-cleanup/stories/3-clarify-skineditormaincomponent-boundaries.md`
  summary: SkinEditorLookAndFeel.h still includes the full Chrome umbrella, so MainComponent (and Session) keep transitive Panel/Table Chrome symbols despite story 3’s narrower direct includes.
  evidence: Story 3 must not touch LookAndFeel (story 5); thinning LookAndFeel includes closes the remaining include-graph gap for H3.

## Resolved at close-out (2026-10-24) — Skin Editor clean-code cleanup story 6

- source_spec: `_bmad-output/specs/spec-skin-editor-clean-code-cleanup/stories/3-clarify-skineditormaincomponent-boundaries.md`
  summary: RESOLVED by story 5 — SkinEditorLookAndFeel.h no longer includes the Chrome umbrella (juce_gui_basics only; Fonts include in .cpp).
  evidence: Close-out CAP-7 reconciliation; see inventory.md residual table and story 5 Implementation Notes.

- source_spec: `_bmad-output/specs/spec-skin-editor-clean-code-cleanup/stories/1-split-skineditorchrome-monolith.md`
  summary: STILL DEFERRED — count-badge width/clamp DRY remains optional Boy Scout (explicit in close-out residual table; not a must-fix hotspot).
  evidence: Confirmed still open at story 6; listed as defer in inventory.md § Close-out residual debt.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-hold-mapping-chrome.md`
  summary: MainComponent bind vs re-arm orchestration (intent switch to applyMapping / enterHeldColour) is only covered indirectly by SkinEditorMappingModePolicy unit tests, not by a non-GUI driver of the MainComponent switches.
  evidence: Verification-gap review; repo keeps Skin Editor GUI out of unit tests; Hold return-click remains a manual chrome check.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-chrome-session-skins.md`
  summary: Skin Editor MainWindow min-width unlock (`windowMinWidth` constrainer) has no unit test in Matrix-Control_Tests.
  evidence: Verification-gap review; GUI DocumentWindow shell is not linked into the unit runner; manual narrow-resize remains the AC check.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-chrome-session-skins.md`
  summary: Mapping-band / body column placement (no Unbound half-split, witness only in nude band) is not asserted via component geometry tests.
  evidence: Verification-gap review; project keeps Skin Editor GUI layout out of unit tests; Idle/Hold witness policy remains covered by MappingModePolicy + chrome token tests.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-chrome-session-skins.md`
  summary: `kMinContentHeight` (480) may leave COLOR too short after adding mapping band + taller left SKINS stack.
  evidence: Blind Hunter; needs live smoke at minimum height to confirm whether a higher floor is required.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-chrome-session-skins.md`
  summary: `drawCountBadge` / count-badge tokens remain after Unbound panel deletion with no callers.
  evidence: Edge Case Hunter; optional Boy Scout; count-badge DRY already deferred in Skin Editor clean-code close-out.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-chrome-session-skins.md`
  summary: Companion Skin Editor clean-code inventory/docs still mention SkinEditorUnboundPanel as live.
  evidence: Blind Hunter; documentation refresh outside this chrome restructure ship.

## Deferred from: code review of spec-skin-editor-chrome-session-skins.md (2026-10-25)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-chrome-session-skins.md`
  summary: Skin Editor shell/body geometry (MainWindow constrainer adoption, layoutBodyPanels / layoutOperationWell) is not unit-tested beyond token and policy helpers.
  evidence: Verification Gap; project keeps Skin Editor GUI out of Matrix-Control_Tests; manual smoke remains.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-chrome-session-skins.md`
  summary: `drawCountBadge` / count-badge tokens remain unused after Unbound panel deletion.
  evidence: Edge Case Hunter; optional Boy Scout; already tracked in Skin Editor clean-code close-out residual.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-chrome-session-skins.md`
  summary: On short displays, `skinEditorMinContentHeight` may exceed usable height; constrainer min is content-driven.
  evidence: Edge Case Hunter; settle with live smoke on a short display / scaled desktop.

- source_spec: `_bmad-output/implementation-artifacts/spec-logo-font-height-30px.md`
  summary: Smoke-check header logo at 30 px font in the 32 px box across UI scales (fit, nudge, width vs neighbours).
  evidence: Blind Hunter; font height ≠ ink height so clip/width risks are unverified without a live look; Intent kept box size unchanged.

## Deferred from: review of spec-skin-editor-palette-add-pending.md (2026-10-27)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-palette-add-pending.md`
  summary: Pending swatch paint / quiet Add selection / onAddPastille pending=true have no automated GUI checks.
  evidence: Project unit pyramid keeps paint() and SkinEditorMainComponent actions out of suite; covered by manual Skin Editor verification.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-palette-add-pending.md`
  summary: After Add, new pending pastille may sit off-screen until the author scrolls.
  evidence: Polish only; not required for core Add/pending/rename behaviour.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-palette-add-pending.md`
  summary: Colour collision still leaves the colour picker on the rejected colour; rename discoverability has no tooltip/hint.
  evidence: Pre-existing picker UX shape and polish; out of this chantier's frozen chrome boundaries.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-edit-and-operation-copy.md`
  summary: No panel-level test that Mapped-column mouseUp routes to edit and Property/State to bind.
  evidence: Repo Skin Editor tests cover pure policy helpers only; Content::mouseUp is not in the test target.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-edit-and-operation-copy.md`
  summary: No component test that onMappedColourClicked clears mapping mode and syncs Palette/COLOR/SV.
  evidence: Main component mapping path is outside unit-test harness; policy enum coverage only.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-edit-and-operation-copy.md`
  summary: No unit test for OPERATION witness prefixMax layout arithmetic.
  evidence: layoutOperationWitness is private on SkinEditorMainComponent; chrome layout tests do not call it.

## Deferred from: review of spec-skin-editor-empty-no-editor-skin.md (2026-10-27)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-empty-no-editor-skin.md`
  summary: Compare can stay toggleable with no editor skin while Palette/Mappings stay empty.
  evidence: Pre-existing session Compare chrome; emptying panels without an editor skin made the dead Compare path more visible but fixing it is a separate session-control change.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-empty-no-editor-skin.md`
  summary: No unit test that empty editorSkinId yields empty Palette/Mappings coaching rows.
  evidence: Repo Skin Editor tests cover pure policy/chrome helpers; panel rebuildRows empty states are GUI and out of the current harness.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-palette-duplicate-colour.md`
  summary: COLOR / setPastilleArgb can still make two already-mapped pastilles share one ARGB, bypassing the bind-time SAME COLOUR guard.
  evidence: Frozen intent allows same-ARGB on setPastilleArgb and only hard-blocks at mapping; refusing Color edits that create mapped twins needs an explicit product decision.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-palette-duplicate-colour.md`
  summary: Same-ARGB mapped collision probe uses case-sensitive pastille name equality while add/rename uniqueness is case-insensitive.
  evidence: Would settle with a fixture whose mapping string differs only by case from the palette entry; factory chart names stay exact-case today.

## Deferred from: spec-gh-36-m6r-master-discovery-fallback (2026-10-28)

- source_spec: `_bmad-output/implementation-artifacts/spec-gh-36-m6r-master-discovery-fallback.md`
  summary: Matias confirmed Matrix-6R Master dump wire length **479** by email (2026-11-27). Product decision: keep discovery acceptance **478 or 479**. Lab dump archived 2026-12-04 in Dropbox `TestLab/SysEx Data/Matrix-6R/2026-12-01-matias-pecile-matrix-6r-tauntek-master-dump.syx` (479 bytes measured; Tauntek firmware; hypothesis that Tauntek enum vs stock boolean explains +1 byte — unproven). Dual acceptance stays unless a later product decision drops 478; no beta.1 code change.
  evidence: Email + Pocket MIDI capture reconstructed to `.syx`; Dropbox Oberheim notes + `TestLab/SysEx Data/Matrix-6R/README.md` updated 2026-12-04. Dropbox root: `/Users/Guillaume/Library/CloudStorage/Dropbox/Dev/Projects/JUCE/Matrix-Control`.
- source_spec: `_bmad-output/implementation-artifacts/spec-gh-36-m6r-master-discovery-fallback.md`
  summary: No MidiManager fixture asserts that `sendSysExWithDelay` pulses editor/outbound activity LEDs after the direct-send notifyActivity wiring.
  evidence: Verification-gap review; MidiActivityTrackerTests cover the tracker alone; optional UX visibility for Inquiry/fallback, cheap only if an existing MidiManager send harness appears.
- source_spec: `_bmad-output/implementation-artifacts/spec-gh-36-m6r-master-discovery-fallback.md`
  summary: No Footer/GUI contract test for detected Matrix-6 with empty deviceVersion after Master fallback.
  evidence: Blind Hunter; CONVENTIONS keep unit suite off paint/Footer; Matias checklist covers manual footer check.

## Deferred from: code review of spec-gh-36-m6r-master-discovery-fallback.md (2026-10-28)

- source_spec: `_bmad-output/implementation-artifacts/spec-gh-36-m6r-master-discovery-fallback.md`
  summary: `forceMasterPullOnNextInquirySuccess_` now also means “run Master discovery fallback on Inquiry timeout” (port-pair force), while the name still reads as Master-pull-after-success only.
  evidence: Blind Hunter; intentional flag reuse per spec Always constraints; clarifying comment or rename is a follow-up naming pass, not required to ship the fallback behaviour.
- source_spec: `_bmad-output/implementation-artifacts/spec-gh-36-m6r-master-discovery-fallback.md`
  summary: Reconfirmed — no MidiManager fixture for `sendSysExWithDelay` activity LED pulses (already deferred above).
  evidence: Verification Gap Reviewer disposition `defer`; still needs a send harness.

## Deferred from: review of spec-settings-presence-check.md (2026-10-29)

- source_spec: `_bmad-output/implementation-artifacts/spec-settings-presence-check.md`
  summary: Update sibling AD-7 / device-setup docs that still describe machine defaults as promptDone + ports + EPROM only (now also PRESENCE CHECK).
  evidence: Intent expanded DeviceConnectionMachineDefaults; `spec-device-setup-cross-project-friction.md` and architecture AD-7 wording were not updated in this chantier.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-presence-check.md`
  summary: Refresh ContextualHelpOverlay Wave 3 static_assert to track Settings HELP registration under `registerPresenceCheckContextualHelp` (or a shared register API).
  evidence: Assert still looks for `registerContextualHelp`; Settings binder was added under a different name.
- source_spec: `_bmad-output/implementation-artifacts/spec-settings-presence-check.md`
  summary: Add PropertiesFile load/save round-trip coverage for `writePresenceCheck` / machine key.
  evidence: seedApvtsState + applyPresenceCheck are tested; file I/O path for the new key is not.

## Deferred from: review of spec-silence-false-error-matrix-6-master.md (2026-10-29)

- source_spec: `_bmad-output/implementation-artifacts/spec-silence-false-error-matrix-6-master.md`
  summary: No unit test drives MidiLogger::analyzeSysExMessage / logSysExReceived to assert the false ERROR string is absent for a 478/479 Master dump.
  evidence: Blind Hunter; helper covers the short-circuit label; full logger path needs log-capture infrastructure not present in the suite.
- source_spec: `_bmad-output/implementation-artifacts/spec-silence-false-error-matrix-6-master.md`
  summary: Matrix-6 Master fallback success still calls logSysExReceived twice (MidiReceiver then fallback handler), producing two identical analysis lines.
  evidence: Blind Hunter; pre-existing double receive-log; silencing ERROR does not require consolidating logs.

## Deferred from: code review of spec-matrix-6-master-only-presence.md + spec-silence-false-error-matrix-6-master.md (2026-10-29)

- source_spec: `_bmad-output/implementation-artifacts/spec-matrix-6-master-only-presence.md`
  summary: `onDevicePresenceTimer` Master-only branch is not exercised end-to-end; tests call eligibility / perform helpers directly.
  evidence: Combined review Blind Hunter + Verification Gap; dual-port timer path not driven by current MidiManager unit fixtures.
- source_spec: `_bmad-output/implementation-artifacts/spec-matrix-6-master-only-presence.md`
  summary: Outbound-busy deferral in `performMatrix6MasterPresenceProof` has no unit test past the no-ports guard.
  evidence: Combined review Blind Hunter + Verification Gap; same dump-available / dual-port fixture gap.
- source_spec: `_bmad-output/implementation-artifacts/spec-silence-false-error-matrix-6-master.md`
  summary: Reconfirmed — MidiLogger receive-log ERROR-absence still untested at call site; double `logSysExReceived` still pre-existing.
  evidence: Combined review Verification Gap; already deferred earlier the same day.

## Deferred from: review of spec-env3-lfo1-trigger-gated-label.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-env3-lfo1-trigger-gated-label.md`
  summary: Expand ENV 1/2/3 LFO 1 TRIGGER contextual help so NORMAL / LFO 1 / G-LFO 1 meanings are clear.
  evidence: Blind Hunter; pre-existing binary-style help; not caused by aligning the gated display string.
- source_spec: `_bmad-output/implementation-artifacts/spec-env3-lfo1-trigger-gated-label.md`
  summary: Add a descriptor/unit check that ENV 1, ENV 2, and ENV 3 LFO 1 TRIGGER choice strings stay identical.
  evidence: Blind Hunter; ENV 3 drifted to a long one-off label once; out of oneshot footprint.

## Deferred from: oneshot review of spec-skin-editor-product-session-persist.md (2026-10-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-product-session-persist.md`
  summary: Add automated coverage for editor-dirty vs session-preference autosave and Discard rewrite keeping productSkinId.
  evidence: Blind Hunter; current DevSkin session tests only JSON round-trip; manual smoke covers the bugfix.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-product-session-persist.md`
  summary: Explicit post-baseline session rewrite after corrupt-session recovery (not only Cream in-memory fallback).
  evidence: Blind Hunter; pre-existing load path; this fix only stopped accidental onChanged timer arming during load.

## Deferred from: oneshot review of spec-skin-editor-mappings-unbound-badge.md (2026-10-30)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-unbound-badge.md`
  summary: Extract shared clamp/width helpers for drawCountBadge / countBadgeWidth (capsule-pad naming cleanup optional).
  evidence: Blind Hunter; pre-existing DRY note from Unbound panel removal; this change only recolored and rounded the orphan API.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-unbound-badge.md`
  summary: Optional tooltip/coaching on Mappings Unbound witness tying the count to Export Unbound = 0.
  evidence: Blind Hunter; mock has no tooltip; problem statement mentions Export opacity but label+badge may be enough.

## Deferred from: review of spec-skin-editor-mappings-column-filters.md (2026-10-31)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-column-filters.md`
  summary: Unit-test `setActiveSkinId` / `clearAllColumnFilters` wiring (PERSISTENCE) without a full Mappings panel harness.
  evidence: Verification Gap; pure ActiveFilters empty-match tests do not exercise panel skin-id clear; manual skin-change remains on the checklist.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-column-filters.md`
  summary: Disambiguate Mapped colour filter when a pastille is literally named Unbound versus unbound cells.
  evidence: Edge Case Hunter; sentinel `Unbound` matches unbound rows only; a pastille named Unbound cannot be isolated separately (pathological rename).

## Deferred from: code review of spec-skin-editor-mappings-column-filters.md (2026-10-31)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-column-filters.md`
  summary: No automated coverage that a PopupMenu result after Editor skin-id change is ignored (`openedForSkinId` guard).
  evidence: Verification Gap; pure column-filter tests still pass if the guard is removed; prefer a manual checklist line over a GUI harness.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-column-filters.md`
  summary: Revalidate Mapped colour filter / open menu values when palette or mappings change while a filter is sticky or a menu is open (stale name → empty tables or black swatch path).
  evidence: Blind + Edge; Clear badge and skin-id clear recover; not required by frozen AC.

## Deferred from: review of spec-skin-editor-colour-picker-fine-control.md (2026-10-31)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-colour-picker-fine-control.md`
  summary: Unit-test colour-gesture coalesce / sticky picker sync on MainComponent (timer + skip syncColourPickerToSelection while gesturing).
  evidence: Verification Gap; needs Skin Editor GUI/timer harness; manual SV-drag AC remains the check for lag and sticky handle.

## Deferred from: oneshot review of spec-skin-editor-mappings-descending-order.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-descending-order.md`
  summary: Add automated coverage for Object combo A-Z ordering and id-to-table-index jump (today covered by manual smoke only).
  evidence: Blind Hunter; ComboBox wiring lives in SkinEditorMappingsPanel Component code; extracting a pure sort/id helper would expand beyond this display-order oneshot.

## Deferred from: review of spec-unify-combobox-slider-buttonlike.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-unify-combobox-slider-buttonlike.md`
  summary: Factor the duplicated former-ButtonLike k4 overlay inventory shared by Skin.cpp and DevSkinSsotSeed.cpp.
  evidence: Blind Hunter; both paths already reference the same ColourElement symbols, but the call lists can drift; extracting a shared helper adds surface beyond a trivial patch.
- source_spec: `_bmad-output/implementation-artifacts/spec-unify-combobox-slider-buttonlike.md`
  summary: Decide merge policy when a Dev JSON contains both classic and remapped *ButtonLike rows for the same key at k4 with different pastilles (last-write-wins today).
  evidence: Edge Case Hunter; force-k4 remap stops wiping classic k1–k3; same-key collision at k4 remains rare for authored skins.
- source_spec: `_bmad-output/implementation-artifacts/spec-unify-combobox-slider-buttonlike.md`
  summary: Add a dedicated HeaderLogoPopupMenu k4 Look consumer test if panel/menu mounts become a project testing pattern.
  evidence: Verification Gap; current coverage follows GPC 3 Look-builder/seed asserts without mounting the logo menu.

## Deferred from: code review of spec-unify-combobox-slider-buttonlike.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-unify-combobox-slider-buttonlike.md`
  summary: Wiring coverage test named for Settings/Computer Patches only exercises Look builders invoked with k4 — it never constructs those panels; rename later or accept Look-builder pattern.
  evidence: Verification Gap (second review pass after Retina scrollbar fix folded in).
- source_spec: `_bmad-output/implementation-artifacts/spec-unify-combobox-slider-buttonlike.md`
  summary: Refresh older Hardware Latency deferred-work bullets that still mention sliderLookButtonLikeFromSkin (API removed by this unify).
  evidence: Blind Hunter; tracking hygiene only.

## Deferred from: oneshot review of spec-skin-editor-product-duplicate-select.md (2026-11-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-product-duplicate-select.md`
  summary: No unit test pins Product Duplicate push-after-session-id vs New/Editor Duplicate no-push ordering.
  evidence: Blind Hunter; SkinEditorMainComponent has no headless harness; regression would need a new fixture.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-product-duplicate-select.md`
  summary: runWithoutLayerChangeNotify still restores onChanged without RAII if action throws.
  evidence: Blind Hunter; pre-existing helper; not introduced by this change.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-product-duplicate-select.md`
  summary: onDelete (and similar mutators) can still fire onChanged while session editorSkinId is stale relative to the layer.
  evidence: Blind Hunter; pre-existing ordering; out of Product Duplicate / New push-policy scope.

## Deferred from: review of spec-skin-editor-progressbar-numberbox-caret.md (2026-11-03)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-progressbar-numberbox-caret.md`
  summary: Slider blink caret still resolves from NumberBox EditorText after NumberBox gained its own Caret pastille.
  evidence: Blind Hunter; frozen Build A Decision explicitly leaves Slider editorCaret retarget out of scope; NumberBox caret remap alone does not move Slider caret.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-progressbar-numberbox-caret.md`
  summary: No automated pin that BankTransferProgressDialog paint requests ProgressBar at ColourSet k4 (seed/getColour tests stay green if dialog reverts to Slider).
  evidence: Verification Gap; CONVENTIONS §8.5 forbids paint()/GUI unit tests; manual Bank Transfer smoke remains the adoption gate.

## Deferred from: code review of spec-skin-editor-progressbar-numberbox-caret.md (2026-11-03)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-progressbar-numberbox-caret.md`
  summary: No automated pin that BankTransferProgressDialog paint requests ProgressBar at ColourSet k4 (seed/getColour tests stay green if dialog reverts to Slider).
  evidence: Blind Hunter + Verification Gap (dedicated code review); CONVENTIONS §8.5; manual Bank Transfer smoke remains the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-progressbar-numberbox-caret.md`
  summary: Slider blink caret still resolves from NumberBox EditorText after NumberBox gained its own Caret pastille.
  evidence: Blind Hunter (dedicated code review); frozen Build A Decision; already deferred from build review.

## Deferred from: review of spec-skin-editor-mappings-link.md (2026-11-03)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: No automated coverage that SkinEditorMainComponent::applyMapping calls propagateMappingToLinkPeers (and Hold retain) after a linked-row bind.
  evidence: Verification Gap; Matrix-Control_Tests does not drive MainComponent mapping orchestration; Layer propagate + MappingModePolicy Hold tests + manual Recap §9 remain the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: propagateMappingToLinkPeers does not transactionally roll back earlier peer writes when a later peer bind/set fails (group can be left with mixed pastilles).
  evidence: Edge Case Hunter; early-return skips Hold retain after failure, but prior successful peer writes stay; full rollback would need Layer API design beyond this build's patch slice.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: alignGroupPastilles aborts mid-loop on writePastilleToKey failure after the link group is already committed, without rolling back the group or prior aligns.
  evidence: Edge Case Hunter; same class of partial-write without transactional undo; manual smoke + alert path remain.

## Deferred from: code review of spec-skin-editor-mappings-link.md (2026-11-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: Passage 1 reconfirmed — no automated MainComponent applyMapping→propagate(+Hold) co-coverage.
  evidence: Verification Gap (chunked review passage 1); same gate as 2026-11-03 entry.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: Passage 1 reconfirmed — non-transactional peer/align writes (partial remap, writer kept, mid-align abort).
  evidence: Edge Case Hunter (chunked review passage 1); still deferred pending Layer transaction API.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: Panel create/merge path does not assert alignGroupPastilles is invoked (pure winnerPastille helper is tested only).
  evidence: Verification Gap (chunked review passage 1); panel orchestration outside current Skin Editor unit harness.

## Deferred from: code review of spec-skin-editor-mappings-link.md (2026-11-05)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: Passage 2 — no automated Cmd/Shift multi-select, Shift-range, or preserve-or-clear panel harness for Mappings selection gestures.
  evidence: Verification Gap (chunked review passage 2); Matrix-Control_Tests still does not drive SkinEditorMappingsPanel mouse handlers; manual selection smoke remains the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: Passage 2 — Hold checkbox attention-yellow chrome (`LookAndFeel::drawToggleButton`) deferred to passage 3 (Hold jaune / codesign / csX / quality gate), not Link UI neighbourhood.
  evidence: Acceptance Auditor (chunked review passage 2); user-scoped out of passage 2. **Implemented in passage 3** (`487a641d` / `3a280bd1`); remaining gap is automated paint pin (see 2026-11-05 passage-3 defer below).

## Deferred from: code review of spec-skin-editor-mappings-link.md (2026-11-05, passage 3)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: Passage 3 — Hold checked attention-yellow chrome has no automated LookAndFeel/paint pin; suite can stay green if fill regresses to grey.
  evidence: Verification Gap; CONVENTIONS / testing rules keep paint() out of unit tests; manual Skin Editor smoke remains the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-mappings-link.md`
  summary: Passage 3 — Skin Editor POST_BUILD codesign/xattr path not run in CI (`USER_COPY_TO_ARTEFACTS_DIR=OFF`); barred-icon fix can vanish locally without automated failure.
  evidence: Verification Gap; closing needs local or optional CI smoke with artefacts copy enabled, not a Matrix-Control_Tests unit.

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-external-json-reload.md`
  summary: Unit tests and permanent missing-file UX for Skin Editor external JSON watch.
  evidence: Blind Hunter oneshot review; deferred to keep the first ship small.

## Deferred from: oneshot review of spec-skin-editor-launch-json-sync.md (2026-11-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-launch-json-sync.md`
  summary: Launch diverge prompt has no 2-poll debounce (unlike live watch), so a mid-write Dropbox save at cold start could offer Reload on truncated JSON.
  evidence: Blind Hunter; intentional immediate launch UX; rare race.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-launch-json-sync.md`
  summary: Escape/close on Import-watch AlertWindow follows Discard (accepts disk fingerprint) with no Cancel that leaves the conflict unresolved.
  evidence: Blind Hunter; shared live-watch AlertWindow result handling.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-launch-json-sync.md`
  summary: Failed Reload still refreshes the watch fingerprint, so a refused parse is not re-prompted until the next disk change.
  evidence: Blind Hunter; pre-existing refuse path from external-json-reload.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-launch-json-sync.md`
  summary: No unit tests for launch fingerprint reconcile branches or session fingerprint persistence.
  evidence: Blind Hunter; same Skin Editor MainComponent test gate as external-json-reload.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-launch-json-sync.md`
  summary: Reload status message does not report skins removed by the reloaded JSON.
  evidence: Blind Hunter; pre-existing reload status helper.

## Deferred from: code review of spec-skin-editor-external-json-reload.md + spec-skin-editor-launch-json-sync.md (2026-11-08)
- Esc/close on JSON Reload/Discard dialog acts as Discard (accept disk fingerprint) — confirmed product choice on 2026-11-08 review.

- Reload status omits removed Editor skins (collectChangedEditorSkins / reloadStatusMessage only report surviving or new Dev skins).
- Permanently missing watched Import JSON stays silent during live poll (transient rename ignored; no clear/announce path).
- No automated coverage for Import-watch poll/debounce/prompt or launch reconcile orchestration (GUI/timer); session-field tests are the nearer patch.
- Frozen Intent in external-json-reload still says "native modal" while product uses themed AlertWindow — update Intent when renegotiating frozen text.
- Launch Out-of-Sync prompt has no 2-poll debounce — intentional cold-start UX already deferred in launch-json-sync triage.

## Deferred from: review of spec-zones-skins-black-duo-cream.md (2026-11-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: CREAM Modales slider and ProgressBar use the same cafe colour for value bar and text, so the value can vanish over the fill.
  evidence: Faithful port of trial `dev:cream-2`; artistic contrast polish was out of scope for this Build.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: CREAM disabled slider text and disabled value bar share `kCafe600`.
  evidence: Same trial fidelity deferral as enabled Modales contrast.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: CREAM ReadOnlyValueField error text matches normal text (`kCafe950`), so device errors look normal.
  evidence: Trial creamVariant for `kTextError`; red error kept on BLACK/DUO only.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: BLACK/DUO Master slider disabled track is blue (`kBlue950`) instead of grey.
  evidence: Likely trial slip kept for fidelity; already noted in Implementation Notes.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: Header / Settings / Computer Patches / logo call sites are not built in the unit-test target.
  evidence: Verification Gap; helpers and matrix pins cover zone→CS; smoke remains the gate for those panels.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: Skin Editor JSON import drops excess colour-set rows without warning and does not role-remap old trial indices.
  evidence: SE pause assumed; compiled product seeds already remapped. Settle ButtonLike vs explicit cs3 order with an import-order fixture if SE resumes.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: No Pause trial JSON fixture in Tests to pin faithful port against `dev:blackduobalanced2` / `dev:cream-2`.
  evidence: Current pins use ColourChart values from the same port; a extracted fixture would catch mis-ports more tightly.

## Deferred from: code review of spec-zones-skins-black-duo-cream.md (2026-11-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: Reconfirmed — CREAM Modales slider/ProgressBar value bar and text share cafe (low contrast).
  evidence: External code review Blind Hunter; faithful trial port; artistic polish still out of intent.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: Reconfirmed — CREAM ReadOnlyValueField error text matches normal text.
  evidence: External code review Blind Hunter; trial creamVariant for kTextError.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: Reconfirmed — Skin Editor JSON import drops excess colour-set rows without warning / role-remap.
  evidence: External code review Blind + Edge; SE pause; compiled product seeds already remapped.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: Reconfirmed — Header / Settings / Computer Patches / logo call sites not built in unit-test target.
  evidence: External code review Verification Gap; helpers + smoke remain the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-zones-skins-black-duo-cream.md`
  summary: Reconfirmed — no Pause trial JSON fixture to pin port against `dev:blackduobalanced2` / `dev:cream-2`.
  evidence: External code review Acceptance Auditor; ColourChart pins from the same port stay circular.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-operation-bar-layout.md`
  summary: Extract a shared helper for Skin Editor min content height used by MainWindow and chrome layout tests.
  evidence: Blind Hunter; MainWindow `skinEditorMinContentHeight` and the unit test re-derive the same stack independently.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-editor-operation-bar-layout.md`
  summary: Rename leftover `kMappingBandHeight` / “band” chrome vocabulary after OPERATION moved onto the title row.
  evidence: Blind Hunter; constant remains a height alias and was left to avoid a wider rename in this oneshot.

## Deferred from: oneshot review of spec-ci-skin-editor-colourpicker-height.md (2026-11-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-ci-skin-editor-colourpicker-height.md`
  summary: Add a DevSkinLayerJson negative case that a non-existing Documents-like path is cleared on session import.
  evidence: Blind Hunter; happy-path temp dir restores CI; product already drops non-directories in readExistingDirectoryProperty.
- source_spec: `_bmad-output/implementation-artifacts/spec-ci-skin-editor-colourpicker-height.md`
  summary: Extract one named tight-pad constant shared by SkinEditorColourPicker preferredHeight/layout and the unit test.
  evidence: Blind Hunter; magic `kPanelContentPad - 5` already duplicated in product before this oneshot.

## Deferred from: code review of spec-skin-designer-blank-start-session.md (2026-11-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-blank-start-session.md`
  summary: MainComponent Load / JSON Sync reload call sites are not pinned to `replaceDesignerSkinsFromJson` (helper refuse/replace is unit-tested; swapping the call back to `importFromJson` would still pass those tests).
  evidence: Verification Gap; Matrix-Control_Tests does not link SkinDesignerMainComponent; overlaps existing MainComponent Session wiring defer.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-blank-start-session.md`
  summary: Window-state hard-cut basename `skin-designer-window.state` has no unit pin (session hard-cut names are covered).
  evidence: Verification Gap; helper is file-local in SkinDesignerMainWindow; manual launch remains the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-blank-start-session.md`
  summary: No automated lock of Session bar order/labels Load → Save → Save as → JSON Sync → Undo/Redo → Compare/Push.
  evidence: Blind Hunter; chrome layout suite does not drive MainComponent Session controls; manual Session smoke remains the gate.

## Deferred from: review of spec-skin-colour-object-ownership.md (2026-11-10)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-colour-object-ownership.md`
  summary: Dialog overlay content fill still reads HeaderPanel Background (not BodyPanel/ChromeText/HorizontalSeparator shared chrome).
  evidence: Blind+Edge; pre-existing borrow left unchanged by ownership pass; remapping HeaderPanel Background still recolours dialog content areas.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-colour-object-ownership.md`
  summary: No automated paint-site checks for Settings tab, Dialog title, About link hover, Footer sticky close, ModulationBus highlights, Ramp badge, or ProgressBar phase labels (seed/look tests only).
  evidence: Blind+Verification Gap; repo leaves GUI paint to Standalone/Skin Editor manual smoke; seed remaps stay green if a getColour call site regresses.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-blank-start-session.md`
  summary: No unit-test harness drives SkinDesignerMainComponent Load/Save/Save as/quit choice wiring (layer/JSON helpers and quit-policy constants are covered; GUI controller is manual).
  evidence: Verification Gap; Matrix-Control_Tests does not link MainComponent; manual Session smoke remains the gate.

## Deferred from: review of spec-pre-push-pytest-ci-mirror.md (2026-11-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-pre-push-pytest-ci-mirror.md`
  summary: Quality-gate wiring tests still assert script/CI substrings rather than executing default vs --lint-only modes end-to-end.
  evidence: Blind Hunter; existing suite style is source-text wiring; adding subprocess contracts would enlarge this chore without catching the known green/red paths already proven manually in the build.

## Deferred from: oneshot review of spec-skin-designer-compare-in-product-remove-push.md (2026-11-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-compare-in-product-remove-push.md`
  summary: Historical Skin Designer SESSION-order docs still list Compare/Push after Undo/Redo (e.g. blank-start-session).
  evidence: Blind Hunter; done specs contradict shipped chrome after Compare moved to Product and Push removed; rewrite only if those docs are revisited.

## Deferred from: review of spec-skin-designer-undo-redo.md (2026-11-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-undo-redo.md`
  summary: No MainComponent harness asserts onChanged burst coalescing, Delete/New/Duplicate one-step recording, or Save/Load/reload dirty+history reset wiring.
  evidence: Verification Gap; MATRIX_BUILD_TESTS does not link SkinDesignerMainComponent; History unit tests stay green if wiring regresses; manual Session smoke remains the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-undo-redo.md`
  summary: Compare gating, text-field deferral, and Session keyPressed are only covered via pure helpers plus EditorialUndoRedoShortcutTests, not through the component key path.
  evidence: Verification Gap; deleting the focus check or mis-wiring canUseDocumentHistory would not fail current tests; text-field policy smoke is manual.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-undo-redo.md`
  summary: Whole-document snapshot copies on every onChanged (including coalesced drag ticks) may jank or grow memory on very large packs; 100-step cap is count-based only.
  evidence: Blind Hunter + Edge Case; intentional snapshot design for this story; revisit with deferred capture or COW if packs become heavy.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-undo-redo.md`
  summary: After more than ~100 edits, a Save marker that fell off the undo stack can never be reached again so Save may stay active after full undo.
  evidence: Edge Case; rare deep-history case; would need marker retention beyond cap or dirty recompute by content equality.

## Deferred from: review of spec-cream-chroma-product.md (2026-11-13)

- source_spec: `_bmad-output/implementation-artifacts/spec-cream-chroma-product.md`
  summary: Logo CREAM/CHROMA row enablement/item id is only indirectly locked (SkinComboBoxItemId == PluginIDs); menu items_ stay private GUI.
  evidence: Verification Gap; reverting the logo row to greyed valueId 0 would not fail unit tests without an extractable skin-row table.
- source_spec: `_bmad-output/implementation-artifacts/spec-cream-chroma-product.md`
  summary: Pre-remap Designer/Trials JSON that stored kBlue400/kOrange400/kYellow400 pastille names now resolve to Soft cream RGB in ColourChart.
  evidence: Blind Hunter; intentional rename with RGB preserved for compiled seeds; old author files keep their own stored ARGB but name→chart lookups can surprise.
- source_spec: `_bmad-output/implementation-artifacts/spec-cream-chroma-product.md`
  summary: README / shipping docs may still describe five skins without naming CREAM/CHROMA.
  evidence: Blind Hunter; docs lag; not required to ship the skin binary.

## Deferred from: review of spec-skin-designer-palette-per-skin.md (2026-11-13)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-palette-per-skin.md`
  summary: JSON Load does not auto-prune fat legacy Designer palettes (one-shot Trials migration was chosen instead of Load prune).
  evidence: Blind Hunter; intentional Depth/Trials decision C; revisit if third-party packs with fat unions become common.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-palette-per-skin.md`
  summary: `isProductPastilleName` remains an always-false API stub and Palette Row still has unused isProduct field.
  evidence: Blind Hunter; cosmetic leftover; remove in a later Designer cleanup when call sites are swept.

## Deferred from: fresh code review of spec-skin-designer-palette-per-skin.md (2026-11-13)

- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-palette-per-skin.md`
  summary: Branch also changes `.cursor/rules` RFCD / communication wording unrelated to palette-per-skin; leave as agent-context drift or split outside code patches.
  evidence: Acceptance Auditor + Blind Hunter; agent-context files route to defer.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-palette-per-skin.md`
  summary: Older deferred-work entry still cites `forceProductToFirstAvailable` after rename to `clearProductSelectionAtLaunch`.
  evidence: Blind Hunter; inventory hygiene only.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-palette-per-skin.md`
  summary: Hollow `isProductPastilleName` / `Row::isProduct` remain (rebuild forces false); no live rename lock regression — keep prior defer.
  evidence: Acceptance Auditor; reconfirmed in fresh branch review.
- source_spec: `_bmad-output/implementation-artifacts/spec-skin-designer-palette-per-skin.md`
  summary: No unit harness that New / Duplicate Product / Compare refuse when Product is empty; smoke remains the gate.
  evidence: Blind Hunter; MainComponent not linked in Matrix-Control_Tests.

- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/1-shared-zone-registry-and-live-look-for-zone-overlay.md`
  summary: Unit-test Header/Settings Led+Peak setColourSet refresh and PluginEditor clearDevSkinOverlay paths.
  evidence: Verification-gap review; resolveZoneColourSet and StandalonePaintState clear are covered, but panel/editor harnesses are not in the unit suite.

- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/1-shared-zone-registry-and-live-look-for-zone-overlay.md`
  summary: Optional registry hygiene — UCS iterable helper, static-assert kZones vs kAllSkinZones, extend DevSkinMatrixTests for zoneMap.
  evidence: Blind Hunter notes; not required for story ACs.

## Deferred from: code review of 1-shared-zone-registry-and-live-look-for-zone-overlay.md (2026-11-14)

- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/1-shared-zone-registry-and-live-look-for-zone-overlay.md`
  summary: Exception Computer Patches / logo call sites not pinned in a panel harness (helper LookFromSkin + zoneColourSet pattern is unit-tested).
  evidence: Verification Gap; panels not linked in Matrix-Control_Tests.
- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/1-shared-zone-registry-and-live-look-for-zone-overlay.md`
  summary: Process-wide SkinZoneOverlay singleton may cross-talk if a host opens multiple editors under Dev; same pattern as other Dev session state.
  evidence: Edge + Blind; maybe-false until multi-editor Dev is a product path.
- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/1-shared-zone-registry-and-live-look-for-zone-overlay.md`
  summary: Update io-and-live-bridge / zone-registry-contract (and story Code Map test pointers) for the live zoneMap field — companion hygiene, not a runtime defect.
  evidence: Blind Hunter; agent-context / companion edit routes to defer.

## Deferred from: Build review of 2-zones-panel-ui-for-matrix-ucs-and-reset.md (2026-11-14)

- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/2-zones-panel-ui-for-matrix-ucs-and-reset.md`
  summary: No automated harness driving SkinDesignerZonesPanel combo/Reset UI; Layer setZoneMap + push pins stay green if panel write paths become no-ops.
  evidence: Verification Gap; Designer GUI follows project manual smoke / done_checkpoint pattern (same as Mappings binds).

## Deferred from: code review of 2-zones-panel-ui-for-matrix-ucs-and-reset.md (2026-11-15)

- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/2-zones-panel-ui-for-matrix-ucs-and-reset.md`
  summary: MCS write controls gated by Zones sub-pages still have no panel harness; Layer/overlay tests stay green if combos/Reset become invisible no-ops.
  evidence: Verification Gap (polish review); same Designer GUI / manual-smoke pattern as prior story-2 defer.
- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/2-zones-panel-ui-for-matrix-ucs-and-reset.md`
  summary: Story 1 frozen tables / Code Map still describe Header Undo/Redo/Panic as an exception after the three-row registry SSOT dropped that row.
  evidence: Blind Hunter; companion/story-1 hygiene — fix edits another spec, not this polish diff.

## Deferred from: Build review of 3-per-skin-zone-map-pack-round-trip-and-mappings-jump.md (2026-11-16)

- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/3-per-skin-zone-map-pack-round-trip-and-mappings-jump.md`
  summary: CAP-4 Zones MCS object-name click → Mappings jump has no panel harness in Matrix-Control_Tests; filter/column pins stay green if the wire dies.
  evidence: Verification Gap + Blind; Designer GUI / manual-smoke pattern (same as story 2 Zones harness).
- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/3-per-skin-zone-map-pack-round-trip-and-mappings-jump.md`
  summary: Companion io-and-live-bridge.md Skin JSON still treats pack field name as an implementation choice and omits soft-vs-push load rules.
  evidence: Blind Hunter; companion doc hygiene outside this code patch.
- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/3-per-skin-zone-map-pack-round-trip-and-mappings-jump.md`
  summary: Story 2 Design Notes still say object names are labels only after CAP-4 wiring landed.
  evidence: Blind Hunter; stale companion/story hygiene beside the new jump.

## Deferred from: code review of 3-per-skin-zone-map-pack-round-trip-and-mappings-jump.md (2026-11-16)

- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/3-per-skin-zone-map-pack-round-trip-and-mappings-jump.md`
  summary: CAP-4 Zones MCS object-name click → Mappings jump has no panel harness in Matrix-Control_Tests; filter/column pins stay green if the wire dies.
  evidence: Verification Gap + Blind + Acceptance Auditor (independent review); reconfirms Build defer — Designer GUI / manual-smoke pattern.
- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/3-per-skin-zone-map-pack-round-trip-and-mappings-jump.md`
  summary: Companion io-and-live-bridge.md Skin JSON still treats pack field name as an implementation choice and omits soft-vs-push load rules.
  evidence: Blind Hunter + Acceptance Auditor (independent review); reconfirms Build defer — companion hygiene.
- source_spec: `_bmad-output/specs/spec-skin-designer-zones-panel/stories/3-per-skin-zone-map-pack-round-trip-and-mappings-jump.md`
  summary: Story 2 Design Notes still say object names are labels only after CAP-4 wiring landed.
  evidence: Blind Hunter + Acceptance Auditor (independent review); reconfirms Build defer — stale sibling-story hygiene.

## Deferred from: review of spec-product-tones-skins-menu.md (2026-11-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-product-tones-skins-menu.md`
  summary: No automated mount of HeaderLogoPopupMenu proving Skin column is three family rows with flyout membership (catalog array tests alone stay green if the menu wiring regresses).
  evidence: Verification Gap; project tests conventionally avoid mounting the logo popup; manual family/chevron/flyout smoke remains the gate.

## Deferred from: code review of spec-product-tones-skins-menu.md (2026-11-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-product-tones-skins-menu.md`
  summary: Tall TONES family flyout can exceed parent window height (host Y-clamped to top; bottom rows unreachable in the menu). Accepted for V1; Cmd/Ctrl(+Shift)+arrows remain the fallback.
  evidence: Code review decision 1→1 (accept for V1); no flyout scroll in this ship.
- source_spec: `_bmad-output/implementation-artifacts/spec-product-tones-skins-menu.md`
  summary: `getSkinVariantId` normalize-on-read is only pinned via `SkinVariants::normalize` unit tests; PluginProcessor getter is not linked in Matrix-Control_Tests.
  evidence: Verification Gap; full processor harness out of current suite scope.
- source_spec: `_bmad-output/implementation-artifacts/spec-product-tones-skins-menu.md`
  summary: Settings / Getting Started call sites for `populateFlatSkinCombo` are not exercised; helper-only combo tests stay green if those surfaces stop calling it.
  evidence: Verification Gap; same GUI-shell gap class as logo mount; manual smoke remains.

## Deferred from: oneshot review of spec-logo-popup-vst3.md (2026-11-17)

- source_spec: `_bmad-output/implementation-artifacts/spec-logo-popup-vst3.md`
  summary: No automated coverage for main-panel-only clamp (`maxTopForMain` / `maxLeftForMain`), outside-dismiss grace rising-edge semantics, or a HeaderLogoPopupMenu mount.
  evidence: Blind Hunter; Matrix-Control_Tests still does not mount the logo popup; manual VST3 short-editor smoke remains the gate.
- source_spec: `_bmad-output/implementation-artifacts/spec-logo-popup-vst3.md`
  summary: Tall TONES flyout may still clip at the parent bottom after main-panel Y clamp; keyboard skin cycle remains the in-product fallback (same V1 accept as TONES ship).
  evidence: Blind Hunter restatement of existing TONES defer; no flyout scroll in this bugfix.

## Deferred from: oneshot review of spec-logo-double-click-ui-scale-reset.md (2026-11-18)

- source_spec: `_bmad-output/implementation-artifacts/spec-logo-double-click-ui-scale-reset.md`
  summary: `spec-logo-popup-vst3.md` Implementation Notes still say Logo abandoned the 200 ms Timer for ComboBox-style `callAsync`; that note is stale after this restore.
  evidence: Blind Hunter; sibling done-spec hygiene — update on next logo-popup touch, not in this bugfix.
- source_spec: `_bmad-output/implementation-artifacts/spec-logo-double-click-ui-scale-reset.md`
  summary: Logo `mouseUp` still arms the delayed popup for non-left buttons (no left-button filter unlike ComboBox).
  evidence: Blind Hunter; pre-existing before the VST3 open-path change; not introduced by restoring the double-click delay.

## Deferred from: review of spec-host-parameter-names.md (2026-11-18)

- source_spec: `_bmad-output/implementation-artifacts/spec-host-parameter-names.md`
  summary: No automated check that parses the markdown inventory SSOT against `HostParameterNames` / descriptor `hostName` values (drift would not fail CI).
  evidence: Blind Hunter; inventory↔code match was verified manually this run; a markdown/codegen pin would settle it.

- source_spec: `_bmad-output/implementation-artifacts/spec-host-parameter-names.md`
  summary: Host-name truncation / collision under short DAW `getName` limits (`<`, `|`, long prefixes) is untested.
  evidence: Blind Hunter maybe-false; multi-DAW intent rejects Live-first truncation hacks; settle with host-specific limit samples if needed.

- source_spec: `_bmad-output/implementation-artifacts/spec-host-parameter-names.md`
  summary: Standing `CONVENTIONS.md` / project-context rule that every new Int/Choice needs `HostParameterNames` + `hostName` was not added.
  evidence: Blind Hunter; spec Implementation Notes already record the formula; broader constitution update left for a docs pass.

## Deferred from: code review of spec-host-parameter-names.md (2026-11-18)

- source_spec: `_bmad-output/implementation-artifacts/spec-host-parameter-names.md`
  summary: `ApvtsValidator` rejects empty `hostName` but does not enforce host-name uniqueness the way it does for ParameterIDs (startup validation is DBG-only; unit tests already cover uniqueness).
  evidence: Blind Hunter + Edge Case Hunter; optional hardening if production validator gains a hard fail path.

- source_spec: `_bmad-output/implementation-artifacts/spec-host-parameter-names.md`
  summary: Patch Mutator Int `hostName` values are outside `ApvtsFactory::getAllIntParameters` / `ApvtsValidator` catalog (pre-existing APVTS layout absence).
  evidence: Edge Case Hunter; hors scope for this chantier; uniqueness test appends Mutator manually.

## Deferred from: spec-diagnostic-logging-support.md (2026-11-18)

- source_spec: `_bmad-output/implementation-artifacts/spec-diagnostic-logging-support.md`
  summary: MidiLogger/ApvtsLogger remain process-wide singletons — multi-instance diagnostic ON/OFF can close or replace another instance's files.
  evidence: Review Edge/Blind; refcount shared logger out of v1 scope; pre-existing singleton pattern.
- source_spec: `_bmad-output/implementation-artifacts/spec-diagnostic-logging-support.md`
  summary: No Matrix-Control_Tests coverage that constructs PluginProcessor and asserts diagnostic on/off end-to-end (processor not linked into tests).
  evidence: Verification-gap; probe file test covers MidiLogger path only.
- source_spec: `_bmad-output/implementation-artifacts/spec-diagnostic-logging-support.md`
  summary: MidiLogger file I/O from MIDI consumer paths remains non-RT-safe when logging is enabled.
  evidence: Pre-existing call sites; SUPPORT toggle does not introduce new audio-thread logging.
- source_spec: `_bmad-output/implementation-artifacts/spec-manual-fr-patch-name-skins.md`
  summary: Align `_bmad/custom/manuel-utilisateur-redaction-fr.md` so Afficheur / PATCH NAME no longer say read-only (otherwise later manual passes may reintroduce the old wording).
  evidence: Blind Hunter; redaction SSOT left intentionally out of this oneshot (single target file was the FR manual).

## Deferred from: spec-audio-from-label.md (2026-11-28)

- source_spec: `_bmad-output/implementation-artifacts/spec-audio-from-label.md`
  summary: Beta guide session/notes checklists still record MIDI SYNTH FROM/TO only and omit Standalone AUDIO FROM listen choice for reproduction notes.
  evidence: Blind Hunter; optional enrichment outside rename oneshot.

## Deferred from: spec-manual-en-user-manual.md (2026-12-01)

- source_spec: `_bmad-output/implementation-artifacts/spec-manual-en-user-manual.md`
  summary: Modulation-bus drag start color is “blue” in FR+EN manuals while redaction SSOT says gray — reconcile against live Look colors.
  evidence: Blind Hunter / Verification Gap; mirrored FR wording intentionally left for a product/docs pass.
- source_spec: `_bmad-output/implementation-artifacts/spec-manual-en-user-manual.md`
  summary: Content gaps shared with FR (Matrix-6/6R MIDI channel guidance, Master utilities on 6/6R, ENTER power-on reset warnings, loopMIDI/port-sharing precision, quarantine H3 missing from TOC, banks 0/1 naming nuance).
  evidence: Blind Hunter; EN twin Build did not expand beyond FR parity.
- source_spec: `_bmad-output/implementation-artifacts/spec-manual-en-user-manual.md`
  summary: Verify Pandoc DOCX internal bookmarks vs GitHub-style `#` anchors for EN/FR manuals after export.
  evidence: Edge Case Hunter maybe-false; settle by clicking TOC/cross-links in the generated DOCX files.

## Deferred from: spec-release-zip-user-docs.md (2026-12-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-release-zip-user-docs.md`
  summary: Confirm Typst compile scripts on the Windows Release runner (Git Bash path conversion to typst.exe).
  evidence: Edge Case Hunter maybe-false (would be high if true); settle on a controlled tag/Release Windows leg or a Windows dry-run of compile-fr/en.

## Deferred from: spec-readme-version-sync.md (2026-12-04)

- source_spec: `_bmad-output/implementation-artifacts/spec-readme-version-sync.md`
  summary: README top badge still says Work in Progress while Current status announces the first public beta.
  evidence: Blind Hunter; pre-existing product messaging mismatch outside the version-token sync scope.

## Deferred from: spec-ams-external-midi-port-visibility.md (2026-03-08)

- source_spec: `_bmad-output/implementation-artifacts/spec-ams-external-midi-port-visibility.md`
  summary: Beta guide revision dates / AMS external-port smoke checklist not expanded for beta.2.
  evidence: Blind Hunter; product-version lines updated; longer guide content out of this oneshot.
- source_spec: `_bmad-output/implementation-artifacts/spec-ams-external-midi-port-visibility.md`
  summary: No unit seam for appendConnectedExternalIds CoreMIDI collection (matching covered; collection needs injectable CFData/IDs).
  evidence: Blind Hunter coverage gap; would need a testable extraction of connection-ID parsing without live CoreMIDI.

- source_spec: `_bmad-output/implementation-artifacts/spec-strig-closed-combo-grayed-outside-unison.md`
  summary: No automated test that a disabled selected ComboBox item greys closed-face label while chrome stays enabled.
  evidence: Blind Hunter; GUI paint path; intent allowed smoke; UnisonKeyboardModePolicy already covered; extend prior StrigUnisonGateHelper GUI-test defer.

## Deferred from: review of spec-changelog-and-root-hygiene.md (2026-12-09)

- source_spec: `_bmad-output/implementation-artifacts/spec-changelog-and-root-hygiene.md`
  summary: extract_changelog_section silently uses the first of duplicate ## [version] headings.
  evidence: Edge Case Hunter; no duplicate in current CHANGELOG; rare authoring mistake.
- source_spec: `_bmad-output/implementation-artifacts/spec-changelog-and-root-hygiene.md`
  summary: finalize does not warn when [Unreleased] still has bullets at tag time.
  evidence: Edge Case Hunter; process nice-to-have outside frozen extract contract.

## Deferred from: oneshot review of spec-patch-mutator-live-seed-disabled-overlay.md (2026-12-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-live-seed-disabled-overlay.md`
  summary: User manuals and beta guides still describe MUTATE/RETRY without live-seed / disabled-freeze behaviour.
  evidence: Blind Hunter; HELP + CHANGELOG updated in-scope; Typst manuals and beta walkthrough steps deferred to keep oneshot footprint small.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-live-seed-disabled-overlay.md`
  summary: No dedicated unit test for copyDisabledModuleBytesFrom choice/MM/name-byte edges or diversity fallback overlay paths.
  evidence: Blind Hunter; covered indirectly by retry_overlaysLiveDisabledModules_afterTweak; expand later if regressions appear.

## Deferred from: code review of spec-patch-mutator-live-seed-disabled-overlay.md (2026-12-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-live-seed-disabled-overlay.md`
  summary: PRD FR-55/FR-56 and Patch Mutator addendum still describe MUTATE from auditioned history result without live-seed / disabled overlay.
  evidence: Blind Hunter; D-083 decision log amended; oneshot deferred planning-doc sync.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-live-seed-disabled-overlay.md`
  summary: Manuals and beta §14 still omit live-seed / disabled-freeze walkthrough checks.
  evidence: Blind Hunter + prior oneshot defer; HELP/CHANGELOG already updated.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-live-seed-disabled-overlay.md`
  summary: No unit test that RETRY diversity compare ignores disabled-module live diffs (`previousForCompare` overlay).
  evidence: Verification Gap; existing overlay test asserts result bytes only.
- source_spec: `_bmad-output/implementation-artifacts/spec-patch-mutator-live-seed-disabled-overlay.md`
  summary: No unit test for disabled-module choice-descriptor overlay path.
  evidence: Verification Gap; int Release byte covered only.

## Deferred from: review of spec-synth-not-connected-overlay.md (2026-12-11)

- source_spec: `_bmad-output/implementation-artifacts/spec-synth-not-connected-overlay.md`
  summary: No MainComponent/editor-shell test that refreshLockDimmingFilm actually applies banner kind before show.
  evidence: Verification Gap; Tests never construct MainComponent; policy and LockDimmingFilm unit coverage remain.
- source_spec: `_bmad-output/implementation-artifacts/spec-synth-not-connected-overlay.md`
  summary: No test that PluginEditor/MainComponent setSkin forwards to the dimming film while the banner is up.
  evidence: Verification Gap; same missing editor-shell harness; LockDimmingFilm::setSkin covered directly.
- source_spec: `_bmad-output/implementation-artifacts/spec-synth-not-connected-overlay.md`
  summary: Lock dimming film has no accessibility name/description while it blocks the body.
  evidence: Blind Hunter; pre-existing film pattern; not in frozen banner intent.
- source_spec: `_bmad-output/implementation-artifacts/spec-synth-not-connected-overlay.md`
  summary: Host hide/show without destroying may skip banner entrance re-arm when kind unchanged.
  evidence: Blind Hunter; uncommon host path; everyday disconnect cycles still re-arm via hidden→show setBannerKind.

## Deferred from: code review of spec-synth-not-connected-overlay.md (2026-12-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-synth-not-connected-overlay.md`
  summary: No automated test of refreshRememberedMidi* / ensureRememberedMidiPortsOpen orchestration (force reopen / close branching).
  evidence: Verification Gap; isExactMidiIdentifierLive covered in isolation; full revive needs MidiManager stand-in or extracted pure decision helper.
- source_spec: `_bmad-output/implementation-artifacts/spec-synth-not-connected-overlay.md`
  summary: Dialog-style grey plate behind the lock banner text (Settings/modal chrome language) not in frozen title+hint stack.
  evidence: Acceptance Auditor soft deviation; not an AC hard miss; product polish call.
- source_spec: `_bmad-output/implementation-artifacts/spec-synth-not-connected-overlay.md`
  summary: MidiPortRoutingPropertyTests helpers still mirror pre-label setMidi*Port writes (no labels / remapped opened id).
  evidence: Verification Gap other finding; test-double drift vs production PluginProcessor::setMidi*Port.

- source_spec: `_bmad-output/implementation-artifacts/spec-public-repo-credibility.md`
  summary: CONTRIBUTING still asks contributors to fill a PR template that is not in the repository.
  evidence: Pull Request Process step 2; `.github/` has issue forms only.
- source_spec: `_bmad-output/implementation-artifacts/spec-public-repo-credibility.md`
  summary: CONTRIBUTING GitHub Actions maintenance still cites sudara/basic-macos-keychain-action while Release is unsigned/ad-hoc.
  evidence: Blind Hunter; paragraph not in this chore’s merge-gate rewrite.
- source_spec: `_bmad-output/implementation-artifacts/spec-public-repo-credibility.md`
  summary: CONTRIBUTING quality-gate prose still says lint_touched.py only covers Source/ and Tests/, omitting Tools/SkinDesigner/.
  evidence: Blind Hunter; pre-existing wording in a section we did not rewrite.
- source_spec: `_bmad-output/implementation-artifacts/spec-public-repo-credibility.md`
  summary: CMake fatal-error text still names old default-macos-* / Intel-Rosetta Cursor presets absent from public CMakePresets.json.
  evidence: Blind Hunter; pre-existing generator guards.
- source_spec: `_bmad-output/implementation-artifacts/spec-public-repo-credibility.md`
  summary: .luthier.json still has copyToArtefactsDir true and maintainer Dropbox/JUCE paths that a regenerate could put back into CMake.
  evidence: Blind Hunter; file outside this chore’s listed scope.
- source_spec: `_bmad-output/implementation-artifacts/spec-public-repo-credibility.md`
  summary: .cursorrules still says presets live in CMakeUserPresets.json after the public CMakePresets.json move.
  evidence: Blind Hunter; agent notes lag the new layout.

## Deferred from: review of spec-preferred-audio-interface-hotplug-restore.md (2026-12-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: Hardware smoke still required for Scarlett off→launch→on restore and voluntary BlackHole lock.
  evidence: Spec Verification manual checks; Implementation Notes state hardware smoke not run; unit tests cover pure decisions only.

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: Preferred hot-plug retry window (800/1600/3200 ms) may be too short for slow USB interfaces after power-on.
  evidence: Review medium; settle with hardware smoke or lengthen retries if Scarlett often misses the window.

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: Ignore/handle failure when reverting to previousSetup after a failed preferred open.
  evidence: Review medium; rare double-failure; needs Standalone holder harness or smoke observation.

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: Stop or skip the launch profile-restore timer series after a successful hot-plug preferred restore.
  evidence: Review low; possible double-open if preferred appears during the launch attempt window.

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: Fingerprint-mismatch refine path reports open success without applying stored channels/rate/buffer.
  evidence: Pre-existing launch refine behaviour inherited by hot-plug; AC still opens preferred endpoints.

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: Reduce repeated CoreAudio scanForDevices / profiles.xml reads on each ADM change and Settings combo change.
  evidence: Review low; functional path correct; optimisation only.

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: PreferredRestoreRetryTimer (and launch timer) are process-static and not explicitly stopped at app shutdown.
  evidence: Same existing launch-timer pattern; only a concern if quitting mid-retry window.

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: Coalesced fast unplug/replug may never observe preferred-missing, leaving voluntary lock set.
  evidence: maybe-false review claim; needs live ADM coalescing evidence to settle.

## Deferred from: code review of spec-preferred-audio-interface-hotplug-restore.md (2026-12-12)

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: No automated proof that PluginEditor ADM changeListenerCallback calls tryRestorePreferredAudioDeviceProfileOnDeviceChange (omitting the call keeps HotPlug unit tests green).
  evidence: Verification Gap; Core decision SSOT covered in units; device-manager/GUI orchestration left to Standalone smoke.

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: No automated proof that Settings paths pass userInitiated=false on non-user sync and call recordExplicitAudioDeviceChoice after successful explicit apply.
  evidence: Verification Gap; pure capture/lock helpers tested; Settings/StandalonePluginHolder harness out of this verification style.

- source_spec: `_bmad-output/implementation-artifacts/spec-preferred-audio-interface-hotplug-restore.md`
  summary: Launch applyAvailableAudioDeviceProfileAtLaunch could ignore plan.touchLastUsed and always bump lastUsed without failing planLaunchProfileOpen unit tests.
  evidence: Verification Gap; pure plan covered; runtime pass-through left to smoke or a holder open/refine harness.
