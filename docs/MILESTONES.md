# Milestones

Deadline: **December 6th, 2026**.

| ID | Milestone | Deliverable | Status |
|----|-----------|-------------|--------|
| M0 | Repository scaffold | Layout, Makefile, header check, docs | Done |
| M1 | Shared core | `PathNode`, binary-heap A* engine, heuristics | Done |
| M2 | Task 1 — Mesh network routing | `findMeshPath` + tests | Done |
| M3 | Task 2 — AUV 3D navigation | `findAUVPath` + tests | Done |
| M4 | Task 3 — Probabilistic hazard routing | `findProbabilisticPath` + tests | Done |
| M5 | Task 4 — Game multi-terrain grid | `findGamePath` + tests | Done |
| M6 | Task 5 — PCB wire routing | `findPCBPath` + tests | Done |
| M7 | Demo and packaging | `main.cpp`, `scripts/package.sh` | Done |
| M8 | Report (LaTeX, NexoZegknost/LaTeX-Template) | `report/` → `<StudentID>.pdf` | Done (fill name and ID) |
| M9 | Course framework | Port to `src/` + doctest suite, 83/83 framework tests | Done |

## Constraints from the specification

- C++ only, headers limited to `<iostream>`, `<fstream>`, `<string>`, `<cmath>`, `<vector>`, `<algorithm>` (enforced by `make check-headers`).
- Submission files: `PathNode.h`, `PathNode.cpp`, `Algo.h`, `Algo.cpp`, `main.cpp`, `<StudentID>.pdf`.
- `printPath` is provided by the LMS and must not be part of the submitted code.
- Folder `<StudentID>/` compressed as a genuine `.rar` archive named `<StudentID>.rar`.
- Naming, tie-breaking and edge rules follow the course framework test suite (see `docs/DESIGN.md`).
