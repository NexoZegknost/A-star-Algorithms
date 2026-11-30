# Design Notes

The conventions below follow the brief (updated version of 25/11/2026), the LMS CodeRunner
results and the course framework test suite (`tests/`).

## Shared engine

Every task builds an explicit directed graph `astar::Graph` (adjacency lists plus one heuristic
value per vertex) and calls `astar::search`.

- Open list: binary heap on `std::push_heap` / `std::pop_heap` (no `<queue>` on CodeRunner).
- Ordering: smallest `f`; ties go to the smaller vertex id (grid cell id `x · n + y` for grid
  tasks); remaining ties (same cell reached with different headings) go to the newest entry.
- Closed set: a vertex is final once expanded and is never re-opened. With an inadmissible
  heuristic (Tasks 2–5 can overestimate) the returned path may therefore be suboptimal; the
  framework expects exactly this behaviour.
- Lazy deletion: stale heap entries are skipped when popped.
- Output: one `PathNode` per step with `g`, the vertex `h` and `f = g + h`.

## Task 1 — Mesh network routing

- Arc `u → v` exists when `weightMatrix[u][v] > 0`, `u ≠ v`; `0` means not connected (matrix may
  be directed).
- `degree(v)` = number of positive entries in row `v` (outgoing links), as confirmed by the LMS
  CodeRunner; the expectation of framework case `task1_test_006` (directed matrix) was updated
  accordingly.
- `Cost(u → v) = w[u][v] + 0.1 · degree(v)`.
- `h(v) = hops(v) · w_min`: `hops(v)` is the BFS hop count from `v` to the goal along arc
  directions, `w_min` the smallest positive latency in the matrix. Admissible and consistent,
  because every arc costs at least `w_min`.
- Labels: vertex indices. `start == goal` returns a single node; no path returns `nullptr`.

## Task 2 — AUV navigation in 3D

- Step cost `w(u, v) · (1 + |z_v − z_u| / 100)`.
- Modes: `1` Manhattan, `2` Euclidean, `3` Chebyshev on `(x, y, z)`.
- Labels: station coordinates `"(x,y,z)"`.

## Task 3 — Probabilistic hazard routing

- Step cost `d(u, v) + λ · P_risk(u, v)`; modes `1` Manhattan, `2` Euclidean, `3` Chebyshev on
  `(x, y)` (mode 3 is used by the LMS although the brief only names the first two).
- `PathNode::pSafe` (default `1.0`, part of the official struct since 25/11/2026) holds
  `∏ (1 − P_risk)` from the start; `printPath(head, true)` prints it.
- Labels: point coordinates `"(x,y)"`.

## Task 4 — Game navigation on multi-terrain grid

- Cell `(x, y)` is `mapGrid[x][y]`, `x` = row, `y` = column.
- Neighbour order: Up, Down, Left, Right, Up-Left, Up-Right, Down-Left, Down-Right.
- Entering flat costs `1`, swamp `2`, obstacles are never entered; diagonal × `1.5` and only
  when both side cells `(x+dx, y)` and `(x, y+dy)` are not obstacles.
- Modes: `1` Manhattan, `2` Chebyshev.
- Output starts with the first move: each node is labelled with the move that reached it.
  `start == goal` returns `nullptr`.

## Task 5 — PCB wire routing with bending penalty

- Grid-to-graph: cell `(x, y)` → vertex `x · n + y`; every free cell links to its free
  8-neighbours with weight `1` (straight) or `1.5` (diagonal), written into `weightMatrix`
  (cleared first). The corner-cutting rule of Task 4 does not apply here.
- The matrix is built even when no route is searched (`start == exit`, blocked endpoints).
- Bending penalty `B = 0.5` whenever a move's direction differs from the previous move.
  The search runs on states `(cell, incoming direction)` (9 per cell: 8 directions plus
  "none" at the start), so the penalty is an ordinary arc weight. Any state on the exit cell is
  a goal.
- Modes: `1` Manhattan, `2` Chebyshev. Output (confirmed by the LMS): every cell of the route
  from the start, named `"(x, y)"` with a space after the comma.

## Instrumentation

`astar::expandedCount` holds the expansions of the last search and, when `astar::eventLog`
points to a vector, every push and expansion is appended as `{type, node, g, h}`
(`type 0` = expand, `1` = push). Only `tools/report_data.cpp` uses it.
