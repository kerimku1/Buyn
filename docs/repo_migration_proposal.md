# Repo layout migration proposal

**Status: PROPOSAL only. Awaiting owner approval. Do not move, rename, or delete any existing folders or files until the owner signs off.**

Inspected the current `main` tree (commit `2eafd1ecbee6dd4b5d230b6111bb8f34b60a48c6`) on 2026-11-10.

## Current top-level layout

| Path | Type | Notes |
|---|---|---|
| `.gitattributes` | file | keep |
| `.gitignore` | file | keep |
| `README.md` | file | keep |
| `code/` | folder | currently contains `torque_calc.py` |
| `data/` | folder | currently contains `torque_80kg.png`, `torque_86kg.png` |
| `docs/` | folder | currently contains `docs/team/` only |
| `notebook/` | folder | currently contains `notebook.md`, `step2_requirements.md` |

## Layout in `00_TEAM_OVERVIEW.md` §6

```
cad/        ME: native CAD, STEP exports, drawings (PDF)
electronics/ EE: schematics, wiring diagrams, harness, photos
firmware/   CS: Teensy code (PlatformIO)
tools/      CS: Python calibration, plotting, log analysis
tests/      QA: test plan, procedures, results, raw logs
docs/       PM: requirements, decision log, risk register, report
data/       raw data and plots (named YYYYMMDD_test-id_run.csv)
```

Engineering notebooks belong in `docs/notebook/<name>.md`.

## Proposed mapping

| Current | Proposed destination | Action (after owner OK) |
|---|---|---|
| `code/torque_calc.py` | `tools/torque_calc.py` | move; this is the analysis script named in the CS guide, not Teensy firmware |
| `code/` (folder) | remove after the file is moved | only if empty |
| `notebook/notebook.md` and `notebook/step2_requirements.md` | `docs/notebook/` (same filenames, or renamed to a person once owners are assigned) | move |
| `notebook/` (folder) | remove after the files are moved | only if empty |
| `data/` | `data/` | stay; later files should follow `YYYYMMDD_test-id_run.csv` |
| `docs/` | `docs/` | stay; PM files (`decision_log.md`, `budget.md`, `risk_register.md`, `status/`) are added here, not by migration |
| _(missing)_ `cad/` | create empty (or with a README) when ME starts | new |
| _(missing)_ `electronics/` | create when EE starts | new |
| _(missing)_ `firmware/` | create when CS starts the PlatformIO tree | new |
| _(missing)_ `tools/` | create as part of the `code/` move | new |
| _(missing)_ `tests/` | create when QA starts | new |

The ME Week 1 work in https://github.com/kerimku1/Buyn/pull/1 already adds `cad/` on the `me/week1-m1-m3` branch, which matches this proposed layout. That PR is separate and is not merged by this proposal.

No files or folders are moved in the pull request that introduces this proposal.
