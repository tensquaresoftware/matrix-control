---
title: 'EN user manual — parallel Markdown from FR source'
type: 'chore'
created: '2026-12-01'
status: 'done'
route: 'dispatch'
review_loop_iteration: 0
baseline_commit: 'b4f231a6f271279cd429567b755fd9ac1c6dde76'
context:
  - '{project-root}/_bmad/custom/manuel-utilisateur-redaction-fr.md'
  - '{project-root}/_bmad-output/project-context.md'
---

<frozen-after-approval reason="human-owned intent — do not modify unless human renegotiates">

## Intent

**Problem:** Musicians who prefer English still lack a Matrix-Control user manual. The French Markdown guide is complete; an English twin was deferred as “à venir,” while README still lists the EN manual as unfinished.

**Approach:** Add a full English Markdown manual beside the French one, same chapter journey and product truth, without replacing FR. Translate prose; keep on-screen UI strings and shared screenshots; dual Pandoc export (EN + FR DOCX names); update README, EN beta guide, and redaction SSOT pointers so agents and readers know both manuals exist.

**Decisions:**
- EXPORT = B — Update `export-user-manual-docx.sh` so EN exports to `Matrix-Control-User-Manual.docx` and FR to a distinct French DOCX name (e.g. `Matrix-Control-Manuel-Utilisateur.docx`) without overwriting.
- COMPANIONS = B — Also update `README.md` (EN manual available), `Documentation/Users/Beta/Matrix-Control-Beta-Test-Guide.txt` (point at EN MD), and `_bmad/custom/manuel-utilisateur-redaction-fr.md` (FR+EN twins; drop “single target file” wording).

## Boundaries & Constraints

**Always:**
- Ship `Documentation/Users/Manuals/Matrix-Control-User-Manual.md` as a complete end-to-end EN guide (23 chapters + opening glossary callout + glossary).
- Mirror FR section order and numbering; reuse `Screenshots/NN-english-slug.*` with English captions; Pandoc figure `{width=100%}`; no `---` between H2 sections.
- Follow editorial rules from `_bmad/custom/manuel-utilisateur-redaction-fr.md` adapted to English prose (beginner DAW/synth audience, professional tone, positive “what exists,” UI in backticks, no developer jargon).
- Verify cited UI labels against `PluginDisplayNames.h` / live product copy; keep alert strings verbatim English.
- Leave `Documentation/Users/Manuals/Matrix-Control-Manuel-Utilisateur.md` unchanged.
- US English spelling and OS path wording; introduce “standalone application (Standalone)” once, then prefer “standalone application”; sort glossary A–Z by English terms; translate §7 ASCII diagram annotations and closing mailto subject.
- Dual export + companion pointer updates per Decisions above.

**Never:**
- Invent product behavior, new screenshots, or French→English UI label “translations” that diverge from the app.
- Touch plugin/app source under `Source/` or change product version numbers unless already present in FR frontmatter values copied through.
- Replace the FR manual or force-translate product names (`Track Generator`, `Patch Mutator`, etc.).
- Expand into Skin Designer docs, beta-guide rewrite beyond the agreed companion touches, or commit/PR unless Guillaume asks.

## I/O & Edge-Case Matrix

| Scenario | Input / State | Expected Output / Behavior | Error Handling |
|----------|--------------|---------------------------|----------------|
| Happy path | FR manual current on branch | New EN MD exists; same 23-chapter journey; screenshots resolve; glossary callout + §23 glossary | N/A |
| UI label fidelity | Control named in FR prose | EN prose cites same backtick label as `PluginDisplayNames.h` | Fix wording; do not invent synonym |
| Shared assets | Existing `Screenshots/` files | EN captions only; no new binary assets required | If a path breaks, fix relative path — do not invent images |
| FR untouched | Diff after Build | Zero content changes to FR MD | Revert accidental FR edits |

</frozen-after-approval>

## Code Map

- `Documentation/Users/Manuals/Matrix-Control-Manuel-Utilisateur.md` -- FR source of truth (~1147 lines); translate; do not edit
- `Documentation/Users/Manuals/Matrix-Control-User-Manual.md` -- new EN deliverable (create)
- `_bmad/custom/manuel-utilisateur-redaction-fr.md` -- editorial SSOT; update for FR+EN twins
- `Source/Shared/Definitions/PluginDisplayNames.h` -- exact UI strings for backtick citations
- `Documentation/Users/Manuals/Screenshots/` -- six shared images (English chrome already); reuse
- `Documentation/Users/Manuals/Export/export-user-manual-docx.sh` -- dual Pandoc export EN + FR DOCX names
- `Documentation/Users/Manuals/Export/Matrix-Control-User-Manual-Template.docx` -- Word reference template (tracked)
- `README.md` -- mark English user manual as available
- `Documentation/Users/Beta/Matrix-Control-Beta-Test-Guide.txt` -- point at EN MD path
- `Scripts/ci/resolve_ci_tier.py` -- `Documentation/**` stays docs-tier (no compile)

## Tasks & Acceptance

**Execution:**
- [x] `Documentation/Users/Manuals/Matrix-Control-User-Manual.md` -- Create full EN translation mirroring FR chapters 1–23, TOC anchors, figures, glossary, mailto -- primary deliverable
- [x] `Documentation/Users/Manuals/Export/export-user-manual-docx.sh` -- Dual export: EN → `Matrix-Control-User-Manual.docx`, FR → `Matrix-Control-Manuel-Utilisateur.docx` -- no overwrite between languages
- [x] `README.md` -- Mark English user manual as available with Manuals path -- status matches ship
- [x] `Documentation/Users/Beta/Matrix-Control-Beta-Test-Guide.txt` -- Point testers at EN MD (drop “in due course”) -- beta path matches ship
- [x] `_bmad/custom/manuel-utilisateur-redaction-fr.md` -- Document FR+EN twin targets; drop single-file-only wording -- agents stay aligned
- [x] Spot-check UI citations against `PluginDisplayNames.h` for high-risk labels (`SETTINGS…`, `BANK UTILITY`, `PATCH MUTATOR`, MIDI LED names, Getting Started) -- prevent stale synonyms

**Acceptance Criteria:**
- Given the FR manual on this branch, when the Build finishes, then `Matrix-Control-User-Manual.md` exists with the same 23-chapter journey and a usable English glossary.
- Given a cited on-screen control, when a reader follows the EN manual, then the backtick label matches the live UI (not a freestyle English paraphrase of the FR gloss).
- Given the FR MD path, when reviewing the diff, then the French manual file is unchanged.
- Given the export script after this Build, when run as documented, then EN and FR DOCX outputs use distinct filenames and do not overwrite each other.
- Given README, EN beta guide, and redaction SSOT after this Build, when read, then they acknowledge the English manual path (and FR+EN twins for agents).

## Implementation Notes

- Created `Documentation/Users/Manuals/Matrix-Control-User-Manual.md` (~1145 lines; FR 1146): same 122 headings, six shared screenshots with EN captions, glossary A–Z, English frontmatter keys, Version/Product-Version copied from FR.
- Dual Pandoc export in `export-user-manual-docx.sh`: EN → `Matrix-Control-User-Manual.docx`, FR → `Matrix-Control-Manuel-Utilisateur.docx`; both DOCX generated successfully (gitignored).
- Companions updated: README status, EN beta guide pointer, redaction SSOT twin targets + dual-export note.
- FR MD unchanged (`git diff` empty). No FR leftover placeholders in EN.
- Spec “23 chapters” wording maps to FR’s 22 numbered H1 chapters + unnumbered Glossary; EN mirrors FR structure (no renumber).
- Known carry-over: modulation-bus drag start color described as blue in FR (and EN); redaction SSOT says gray — left aligned with FR pending a product/docs reconcile outside this Build.
- Verification diff: `/tmp/matrix-control-manual-en-verify.diff`.
- Review patches: §12 Unsaved patch sentence; glossary A–Z + Browsing focus; README completed-status line; export early pandoc check; EN beta guide repo/ZIP path wording.

## Spec Change Log

## Review Triage Log

- Blind Hunter — §12 dangling “Only then…” after `UNSAVED STATE` → **medium** → **patch** (rewrote to “Once you choose an option in the box…”).
- Blind Hunter — bus drag color blue vs SSOT gray → **medium** → **defer** (pre-existing FR wording mirrored; product/docs reconcile outside this Build).
- Blind Hunter — banks 0/1 “no names stored” vs STORE/name return → **low** → **defer** (same FR wording; content reconcile later).
- Blind Hunter — TOC missing quarantine H3 / clumsy §5 links / glossary Group labels / Groups wording → **low** → **defer** (TOC omission mirrors FR; other items FR-parity or cosmetic).
- Blind Hunter — glossary A–Z Panel/PANIC and Standalone order; Navigation vs browsing focus → **medium** → **patch** (reordered + renamed to Browsing focus).
- Blind Hunter — missing glossary terms / Matrix-6 MIDI channel / Master 6/6R / ENTER reset / loopMIDI / security / OS versions / support-legal / PDF ship / parity tooling / editorial ranges → **low**/**medium** → **defer** or **false** (intent was EN twin of FR + companions, not a content expansion pass; many items identical in FR).
- Blind Hunter — spec “23 chapters” vs 22+glossary → **false** (fix would edit this Build’s spec; implementation notes already record FR mirror).
- Edge Case Hunter — export aborts before FR if EN/pandoc fails → **medium** → **patch** (early `command -v pandoc` with clear error).
- Edge Case Hunter — Pandoc DOCX bookmark IDs may differ from GitHub anchors → **maybe-false** → **defer** (unverified without DOCX bookmark audit; settle by opening exported DOCX links).
- Edge Case Hunter — legacy DOCX name now EN → **false** (intentional EXPORT=B decision; FR has distinct filename).
- Edge Case Hunter — glossary sort Panel/Standalone → **medium** → **patch** (same as Blind Hunter glossary fix).
- Edge Case Hunter — redundant Standalone see-also → **low** → rejected (everyday impact negligible; keep FR-style alias row).
- Edge Case Hunter — claim “23 chapters” → **false** (spec-edit finding).
- Edge Case Hunter — beta guide bare relative path → **medium** → **patch** (clarify repo root / release ZIP `Documentation/`).
- Edge Case Hunter — README ✅ inside evolving list → **low** → **patch** (moved completed manual line above evolving list).
- Verification Gap — no verification gaps on deterministic code → **false**/N/A (docs chore; export has no CI consumer pattern).
- Verification Gap — other: FR beta guide unchanged → **false** (already points at FR; no stale “coming soon”).
- Verification Gap — other: bus color carry-over → **defer** (same as Blind Hunter defer).
- Verification Gap — other: “23 chapters” wording → **false** (spec-edit).

## Design Notes

- Filename follows `Matrix-Control-<Title>.md` next to the FR PascalCase file (not obsolete `Documentation/Users/user-manual.md`).
- Frontmatter: English keys (`Organization`, `Author`, `Project`, `Title`, `Version`, `Product-Version`, `Revision`); copy Version / Product-Version values from FR; set Revision to this Build’s date note.
- Translation quality bar: natural professional EN manual prose, not literal calque; keep product vocabulary rules from the FR SSOT (synth, patch, Matrix-6/6R spacing, modulation bus, etc.).
- Large content: implement chapter batches; self-check TOC links and figure paths after each batch.

## Verification

**Commands:**
- `test -f Documentation/Users/Manuals/Matrix-Control-User-Manual.md && wc -l Documentation/Users/Manuals/Matrix-Control-User-Manual.md` -- expected: file exists; line count in the same order of magnitude as FR (~1100+)
- `git diff -- Documentation/Users/Manuals/Matrix-Control-Manuel-Utilisateur.md` -- expected: empty
- `rg -n 'Capture d.écran|À placer ici' Documentation/Users/Manuals/Matrix-Control-User-Manual.md` -- expected: no FR leftover placeholders
- If EXPORT ≠ A: `bash Documentation/Users/Manuals/Export/export-user-manual-docx.sh` (or documented EN invocation) -- expected: DOCX written without error when Pandoc is available

**Manual checks (if no CLI):**
- Skim EN §1, §6 Getting Started, §9 Bank Utility, §13 patch edit, §23 glossary for tone and UI backtick fidelity
- Confirm six `![...](Screenshots/...)` paths still resolve
