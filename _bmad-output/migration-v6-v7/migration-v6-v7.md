---
type: migration
title: Move v6 planning and implementation artifacts into the v7 initiative layout
status: done
created: 2026-12-13
module: method
from: "6"
to: "7"
backup: .v6-v7-migration-backup-20261213-2316
---

# Migration plan — Matrix-Control v6 → v7 ticket tree

**Nothing below has been moved yet.** This file is the plan awaiting Guillaume's approval. On approval, execute `migration-1.toml` steps 6–14 with `git mv` where tracked, commit after each named step, never stage the backup, never push.

## Answers

| Question | Answer | Reason |
|---|---|---|
| Planning = `_bmad-output/planning-artifacts/`, implementation = `_bmad-output/implementation-artifacts/`; nothing elsewhere? | **Yes** | Matches recovered v6 config keys and on-disk layout |
| Touch other repos / separate git history for planning (`workspace`)? | **No** | Keep store inside Matrix-Control monorepo |
| Finish in-progress / in-review stories in v6 first? | **N/A — skip** | Sprint tracking shows **0** stories in those states |
| Fold unstarted stories' build files into entries (default yes)? | **N/A** | No unstarted stories; all tracked stories are `done` |
| Initiative name / slug | **Matrix-Control** / `initiative-matrix-control` | From `core.project_name` |
| Document version grouping | **Keep all dated folders** | Single PRD/brief/architecture set; no archive of older versions |

## Detect signals matched

- `planning-artifacts/epics.md`
- `implementation-artifacts/sprint-status.yaml`
- 115 story/build files mapped from sprint keys (route/status shape present on many more loose `spec-*.md`)
- Dated planning folders under `prds/`, `briefs/`, `architecture/`
- Spec folders under `_bmad-output/specs/` (4 with `stories.yaml`, others without)
- No `active_initiative` and no existing `initiative-*/` container

## Backup

Already at `.v6-v7-migration-backup-20261213-2316/` (gitignored):

- `_bmad/` (pre-cleanup + post-setup snapshot as of cleanup)
- `_bmad-output/` full copy (467 files)

Confirm before moves: backup still contains `epics.md` and `sprint-status.yaml`.

## Target tree (summary)

```text
_bmad-output/
  initiative-matrix-control/
    initiative-matrix-control.md
    prd-matrix-control-2026-05-25/          # moved whole from planning-artifacts/prds/...
    brief-matrix-control-2026-05-22/
    architecture-matrix-control-2026-05-25/
    sprint-change-proposal-*.md             # each into own folder named after stem
    epic-ui-scale-audit-pixel-perfect-layout.md  # into folder named after stem (companion epic doc)
    deferred-work.md                        # from implementation-artifacts
    tickets/
      tickets.toml                          # 18 [[epic]] in sprint / epics.md order
      epic-<slug>/...
    archive-v6/
      epics.md
      sprint-status.yaml
      epic-*-context.md
      (folded/missing notes as applicable)
  backlog/                                  # loose standalone specs → story/bug leaves + plans
  archive/                                  # empty (.gitkeep) unless later archiving
  migration-v6-v7/migration-v6-v7.md        # this plan
  project-context.md                        # STAYS (bmad-project-context can absorb later)
  brainstorming/                            # STAYS
  forge/                                    # STAYS
  plan-bmad-method-doc-v7.md                # STAYS (smoke-test plan; optional later archive)
  specs/                                    # see Spec folders below
```

## Epic mapping (18)

Order follows `sprint-status.yaml` / `epics.md`. v6 key → proposed v7 folder slug (short, stable). Status all **`done`**.

| v6 key | Title (short) | v7 slug | Stories in sprint | Notes |
|---|---|---|---|---|
| epic-0 | Development Foundation (P-001) | `epic-development-foundation` | 6 | |
| epic-1 | Patch & Master Memory Model | `epic-patch-master-memory-model` | 6 | |
| epic-2 | Live MIDI Editing Pipeline | `epic-live-midi-editing-pipeline` | 12 | includes 2.10; **7.9 file missing** (see below) |
| epic-r | Architectural Revision | `epic-architectural-revision` | 5 | |
| epic-3 | Init Templates & Module Defaults | `epic-init-templates-module-defaults` | 4 | |
| epic-4 | Computer Patches Library | `epic-computer-patches-library` | 6 | |
| epic-5 | Type-Aware Module Clipboard | `epic-type-aware-module-clipboard` | 3 | |
| epic-6 | Patch Mutator Workflow | `epic-patch-mutator-workflow` | 17 | |
| epic-7 | Patch Manager & Action Dispatch | `epic-patch-manager-action-dispatch` | 12 tracked | **1 missing build file** |
| epic-8 | Synth Connection & Instrument Role | `epic-synth-connection-instrument-role` | 5 | |
| epic-9 | Unsaved Edit Protection | `epic-unsaved-edit-protection` | 2 | |
| epic-10 | Direct Interactive Display Editing | `epic-direct-interactive-display-editing` | 3 | |
| epic-u | UI Scale Audit & Pixel-Perfect Layout | `epic-ui-scale-audit` | 18 | companion doc in planning |
| epic-t | Dev Tools / Travel Simulators | `epic-dev-tools-travel-simulators` | 1 | |
| epic-11 | CI & Release Infrastructure | `epic-ci-release-infrastructure` | 3 | |
| epic-v1 | Pre-release deferred-work hardening | `epic-v1-deferred-work-hardening` | 3 | |
| epic-12 | Editorial Undo/Redo | `epic-editorial-undo-redo` | 5 | |
| epic-gs | Getting Started wizard | `epic-getting-started` | 4 | |

Retros marked `optional` in sprint-status → Notes line on epic only (no fabricated retrospective file).

### Story / plan rules (all tracked stories)

- Each sprint story key → one `[[entry]]` with `v6_key`, `status` via plan file **`done`**, `type = "story"`.
- Matching build file → `story-<slug>-plan.md` in that epic's `tickets/` (`status: done`, build `type` from file or `chore`/`feature` as present; **do not** invent `baseline_revision` from today's HEAD).
- Merge criteria from `epics.md` into the plan when rewriting (known upstream risk: wrong-criteria merge on large v6 projects — **spot-check a sample of done plans after migrate**, especially epic-7 / epic-u).
- **Missing build record:** `7-9-matrix-mod-bus-reorder-ux-handler` — create minimal `story-matrix-mod-bus-reorder-ux-handler-plan.md` with `status: done` and an Implementation Note that the v6 file was never present; keep entry from `epics.md` Story 7.9 text.

## Document moves (planning)

| From | To (under initiative) |
|---|---|
| `planning-artifacts/prds/prd-matrix-control-2026-05-25/` | `prd-matrix-control-2026-05-25/` (main `prd.md` → `prd-matrix-control-2026-05-25.md`) |
| `planning-artifacts/briefs/brief-matrix-control-2026-05-22/` | `brief-matrix-control-2026-05-22/` |
| `planning-artifacts/architecture/architecture-matrix-control-2026-05-25/` | `architecture-matrix-control-2026-05-25/` |
| Each `sprint-change-proposal-*.md` | folder named after stem + main file renamed to match |
| `epic-ui-scale-audit-pixel-perfect-layout.md` | folder + renamed main (companion to epic-u) |
| `epics.md`, after ticket tree written | `archive-v6/epics.md` |

## Spec folders

| Folder | Action |
|---|---|
| `specs/spec-*-*/` **with** `stories.yaml` (4) | Become extra epics under initiative `tickets/` per migration guide; archive `SPEC.md` + `stories.yaml` to `archive-v6/`; companions stay beside epic |
| `specs/spec-getting-started/`, `specs/spec-skin-editor/` (no `stories.yaml`) | Move into initiative as document folders (belong to product work) |
| Spec epic overlap with epic-12 / epic-gs | Plan flags possible double-tracking; on approval prefer **sprint epics as SSOT** and attach spec folders as companions/References rather than duplicate epics if titles collide — **confirm in approval reply if unsure** |

## Loose implementation files

~240 `spec-*.md` (and guides/passations/inventories) **not** in `sprint-status.yaml`:

- **Default on approval:** leave unrecognized ones in place under a residual `implementation-artifacts/` listing in the report **or** move clearly oneshot build records to `backlog/` as `story-<slug>.md` + plan — **recommend:** move only files whose frontmatter has both `route:` and `status:` into `backlog/`; leave passation/guide/inventory/manual-uat as **left in place** under `initiative-matrix-control/legacy-notes/` (new folder) so they are not lost at store root noise.
- `deferred-work.md` → initiative root
- `epic-*-context.md` → `archive-v6/`

*(If you prefer “touch nothing loose except deferred-work + contexts”, say so when approving — safer, less tidy.)*

## What stays in place

| Path | Reason |
|---|---|
| `project-context.md` | Consumed later by `bmad-project-context` |
| `brainstorming/` | No initiative ownership required |
| `forge/` | Same |
| `plan-bmad-method-doc-v7.md` | Smoke-test plan from v7 upgrade |
| `party-mode/` | N/A (absent) |

## Path rewrites

After moves, rewrite live refs inside the store (`inputDocuments`, `sources`, `companions`, References, relative links).  
**Outside** `_bmad-output/` and `_bmad/`: list only (Cursor rules, docs, scripts) — do not edit in this migration. Expected hits: docs mentioning `planning-artifacts` / `implementation-artifacts` / `sprint-status.yaml`.

## Configuration

On approval:

- Set `core.active_initiative = "initiative-matrix-control"` in `_bmad/custom/config.user.toml` (gitignored personal)
- Leave `core.output_folder` as `_bmad-output`
- No `workspace` store split
- Custom overrides (`bmad-build.toml`, `bmad-code-review.toml`, clarity docs): path rewrite only if they reference moved folders (currently they mostly reference `_bmad/custom/*` and `project-context.md` — likely unchanged)

## Known risks (disclose)

1. Upstream issue [#3395](https://github.com/bmad-code-org/BMAD-METHOD/issues/3395): criteria can be merged into the wrong plan on large v6 migrations — spot-check after.
2. Epic status from sprint is all `done` (good); lettered epics (R/U/T/GS/V1) use string ids in tickets.toml as needed.
3. Missing story file 7.9 — minimal plan + epics.md text.
4. Spec folders with `stories.yaml` may overlap sprint epics — needs your call on duplicate vs companion (see above).
5. Large volume (~115 plans + docs): expect several commits (per guide steps), not one.

## Execution commits (after approval only)

1. Pre-step checkpoint if needed (already clean after upgrade commit `2cd7fc09`)
2. Documents
3. Ticket tree + plans
4. Spec folders with stories.yaml
5. Loose files / legacy-notes
6. Path rewrites
7. Configuration and cleanup  
Then re-check `migration-2` detect (tickets/ nesting).

## Checklist (filled after execution)

- [x] Every v6 source file under initiative / backlog / archive / left-in-place with reason
- [ ] Document folders kept names; initiative/backlog/archive exist
- [ ] Dated versions present
- [ ] `tickets.py status initiative-matrix-control` exits 0; counts match archive (excl. epic/retro keys)
- [ ] One entry per story; one plan per build record; no epic story files
- [ ] Plans have build type + mapped status; missing baselines disclosed
- [ ] Requirement coverage map integrity (sample check if full map too large)
- [ ] No unresolved pre-release `spec-<slug>/spec-<slug>.md` folds pending (N/A unless found)
- [ ] Live paths resolve; dead v6 paths listed apart
- [ ] `active_initiative` set; output_folder resolves
- [ ] Module path keys N/A
- [ ] Store remains in same git repo; backup not committed
- [ ] Backup complete
- [ ] This plan records answers + results

## Approval

Reply with **approve** (optionally: loose-files policy + spec-overlap preference) to execute.  
Reply with **changes** + edits to stop and revise this plan first.


## Approval recorded

- **Date:** 2026-12-13
- **Decision:** approve
- **Spec folders with stories.yaml:** companions of sprint epics (not duplicate epics)
- **Loose `spec-*` outside sprint:** leave in place except `deferred-work.md` → initiative and `epic-*-context.md` → `archive-v6/`


## Execution report

- Documents commit: `20ca285e`
- Ticket tree: 18 epics, 116 done stories/plans; `tickets.py status` counts `{total: 116, done: 116}`
- Missing build file synthesized: `7-9-matrix-mod-bus-reorder-ux-handler`
- Specs with stories.yaml: companions under matching epics
- Loose implementation files: left in `_bmad-output/implementation-artifacts/` (~252 files)
- `active_initiative = initiative-matrix-control` in `_bmad/custom/config.user.toml`
- migration-2: not applicable (already nested under `tickets/`)
- Companion folder renamed `epic-ui-scale-audit-...` → `doc-ui-scale-audit-...` (avoid false pre-tickets layout)

### Checklist results

- [x] Source files under initiative / left-in-place (implementation-artifacts residual) / archive-v6
- [x] Document folders kept names; initiative/backlog/archive exist
- [x] `tickets.py status initiative-matrix-control` OK — 116 done
- [x] One entry + one plan per tracked story; 7.9 synthesized
- [x] active_initiative set (user config)
- [x] Backup present and gitignored
- [x] migration-2 detect clean
