# Submission

The assignment is submitted in two separate steps.

## 1. CodeRunner (one question per task)

Paste the whole file into the answer box of the matching question. Each file holds the
`PathNode` struct, the A* helpers it needs and one task function; it has no `#include`,
no `printPath` and no `main`, because the LMS template provides them.

| Question | File |
|----------|------|
| Task 1 — `findMeshPath` | `coderunner/task1_mesh.cpp` |
| Task 2 — `findAUVPath` | `coderunner/task2_auv.cpp` |
| Task 3 — `findProbabilisticPath` | `coderunner/task3_probabilistic.cpp` |
| Task 4 — `findGamePath` | `coderunner/task4_game.cpp` |
| Task 5 — `findPCBPath` | `coderunner/task5_pcb.cpp` |

`make check-submission` compiles each file the way the LMS does and runs it against the
framework tests of its task.

## 2. File submission (`<StudentID>.rar`)

```bash
scripts/package.sh <StudentID>
```

Creates `dist/<StudentID>.rar` with the folder `<StudentID>/` containing `PathNode.h`,
`PathNode.cpp`, `Algo.h`, `Algo.cpp`, `main.cpp` (from `demo/`) and `<StudentID>.pdf`
(from `report/BaoCao.pdf`). It must be a genuine RAR archive; on Windows the same folder can be
compressed with WinRAR.
