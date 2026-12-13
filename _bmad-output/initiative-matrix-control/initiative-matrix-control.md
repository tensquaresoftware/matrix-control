---
type: initiative
title: "Matrix-Control ships as a cross-platform Oberheim Matrix editor"
sources:
  - _bmad-output/initiative-matrix-control/prd-matrix-control-2026-05-25/prd-matrix-control-2026-05-25.md
companions:
  - _bmad-output/initiative-matrix-control/architecture-matrix-control-2026-05-25/architecture-matrix-control-2026-05-25.md
  - _bmad-output/initiative-matrix-control/brief-matrix-control-2026-05-22/brief-matrix-control-2026-05-22.md
status: done
risk: low
---

# Matrix-Control ships as a cross-platform Oberheim Matrix editor

## Description

Historical v6 planning and delivery for Matrix-Control, migrated into the v7 initiative ticket tree. Product requirements remain in the PRD companion; this envelope records the epic-level contract and Done state.

## Outcome

Users edit and manage Matrix-6/6R/1000 patches from a modern plugin and standalone app across macOS, Windows, and Linux.

## Requirements

- **R1 (E0):** WHEN epic Development Foundation (P-001) is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R2 (E1):** WHEN epic Patch & Master Memory Model is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R3 (E2):** WHEN epic Live MIDI Editing Pipeline is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R4 (ER):** WHEN epic Architectural Revision (Audio/MIDI Host Model) is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R5 (E3):** WHEN epic Init Templates & Module Defaults is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R6 (E4):** WHEN epic Computer Patches Library is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R7 (E5):** WHEN epic Type-Aware Module Clipboard is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R8 (E6):** WHEN epic Patch Mutator Workflow is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R9 (E7):** WHEN epic Patch Manager & Action Dispatch is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R10 (E8):** WHEN epic Synth Connection & Instrument Role is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R11 (E9):** WHEN epic Unsaved Edit Protection is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R12 (E10):** WHEN epic Direct Interactive Display Editing is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R13 (EU):** WHEN epic UI Scale Audit & Pixel-Perfect Layout is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R14 (ET):** WHEN epic Dev Tools / Travel Simulators is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R15 (E11):** WHEN epic CI & Release Infrastructure is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R16 (EV1):** WHEN epic Pre-release deferred-work hardening is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R17 (E12):** WHEN epic Editorial Undo/Redo for Patch Editing is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.
- **R18 (EGS):** WHEN epic Getting Started wizard is complete, Matrix-Control shall deliver that capability as recorded in the v6 sprint.

## Constraints

- MIDI/SysEx behavior stays faithful to Oberheim Matrix protocol documentation.
- Core must not depend on GUI.

## Done when

- All migrated epics are `done` in the ticket tree.
- Plugin and Standalone continue to build and ship from the repository mainline.

## Boundaries

- Non-goal: re-litigate completed v6 stories during migration.
- Spec folders with `stories.yaml` are companions, not duplicate epics.

## References

- prd — _bmad-output/initiative-matrix-control/prd-matrix-control-2026-05-25/prd-matrix-control-2026-05-25.md
- architecture — _bmad-output/initiative-matrix-control/architecture-matrix-control-2026-05-25/architecture-matrix-control-2026-05-25.md
- brief — _bmad-output/initiative-matrix-control/brief-matrix-control-2026-05-22/brief-matrix-control-2026-05-22.md
- archive — _bmad-output/initiative-matrix-control/archive-v6/epics.md

## Notes

- Decision: 2026-12-13 — migrated from v6 planning-artifacts + implementation-artifacts via bmad migrate method.
- Decision: 2026-12-13 — specs with stories.yaml attached as epic companions, not new epics.
