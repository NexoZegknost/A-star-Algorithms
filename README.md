# A* Algorithms — CO1007 Discrete Structures Assignment

Five pathfinding problems solved with one A* engine, built on the course framework
(`src/`, `tests/` with doctest, `.devcontainer/`, `.vscode/`) and restricted to the
CodeRunner headers `<iostream> <fstream> <string> <cmath> <vector> <algorithm>`.

| Task | Function | Problem |
|------|----------|---------|
| 1 | `findMeshPath` | Mesh network packet routing with congestion penalty |
| 2 | `findAUVPath` | AUV submarine navigation in 3D space |
| 3 | `findProbabilisticPath` | Probabilistic pathfinding under hazard risk |
| 4 | `findGamePath` | Game character navigation with multi-terrain obstacles |
| 5 | `findPCBPath` | VLSI PCB wire routing with bending penalty |

## Layout

```
src/                PathNode.{h,cpp} (framework), Algo.{h,cpp} (implementation)
tests/              Framework doctest suite (83 cases) and input data
demo/main.cpp       Demo program, submitted as main.cpp
submission/         What gets submitted: CodeRunner answers per task + packaging notes
report/             LaTeX report (NexoZegknost/LaTeX-Template, HCMUT_01_Report)
tools/              Trace and benchmark generator used by the report
docs/               Design notes, sample output, report data
scripts/            Header check, CodeRunner check, submission packaging
.devcontainer/  .vscode/   Framework development container and debug configs
```

## Build and test

Framework commands (run from the repository root, also inside the Dev Container):

```bash
g++ -o main_debug src/*.cpp tests/*.cpp -I . -std=c++11
./main_debug                           # all 83 test cases
./main_debug --test-suite="TASK_3"     # one task
./main_debug --test-case="task4_test_005"
```

Make shortcuts:

```bash
make test          # header check + framework tests
make demo          # build and run demo/main.cpp
make report-data   # regenerate docs/report_data.txt
make check-submission  # test the CodeRunner answers in submission/coderunner
```

## Report

Fill `\HoTen` and `\MSSV` at the top of `report/main.tex`, then build with XeLaTeX:

```bash
cd report && make          # or compile.bat on Windows -> BaoCao.pdf
```

## Submission

See [submission/README.md](submission/README.md): CodeRunner answers per task, then the
`<StudentID>.rar` package built by `scripts/package.sh <StudentID>`.

Design decisions: [docs/DESIGN.md](docs/DESIGN.md).
