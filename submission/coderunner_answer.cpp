#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

#ifndef PATHNODE_H
#define PATHNODE_H
struct PathNode
{
    string name;
    double f;
    double g;
    double h;
    PathNode *next;
    double pSafe = 1.0;
};
#endif


namespace astar {

const double INF = 1e18;
const double EPS = 1e-9;
const int MAX_NODES = 100;

struct Edge {
    int to;
    double cost;
};

struct Graph {
    vector<vector<Edge> > adj;
    vector<double> h;
    int statesPerVertex;

    explicit Graph(int size, int statesPerVertex = 1)
        : adj(size), h(size, 0.0), statesPerVertex(statesPerVertex) {}

    int vertexOf(int node) const { return node / statesPerVertex; }

    int size() const { return static_cast<int>(adj.size()); }

    void addEdge(int from, int to, double cost) {
        Edge edge = {to, cost};
        adj[from].push_back(edge);
    }
};

struct OpenEntry {
    double f;
    double g;
    double h;
    int vertex;
    long order;
    int node;
};

struct OpenEntryGreater {
    bool operator()(const OpenEntry &a, const OpenEntry &b) const {
        if (fabs(a.f - b.f) > EPS) return a.f > b.f;
        if (a.vertex != b.vertex) return a.vertex > b.vertex;
        return a.order < b.order;
    }
};

class OpenList {
public:
    OpenList() : counter_(0) {}

    bool empty() const { return heap_.empty(); }

    void push(int node, int vertex, double g, double h) {
        OpenEntry entry = {g + h, g, h, vertex, counter_++, node};
        heap_.push_back(entry);
        push_heap(heap_.begin(), heap_.end(), OpenEntryGreater());
    }

    OpenEntry pop() {
        pop_heap(heap_.begin(), heap_.end(), OpenEntryGreater());
        OpenEntry top = heap_.back();
        heap_.pop_back();
        return top;
    }

private:
    vector<OpenEntry> heap_;
    long counter_;
};

struct SearchResult {
    bool found;
    vector<int> nodes;
    vector<double> g;
};

const int EVENT_EXPAND = 0;
const int EVENT_PUSH = 1;

long expandedCount = 0;
vector<vector<double> > *eventLog = nullptr;

void record(int type, int node, double g, double h) {
    if (eventLog == nullptr) return;
    vector<double> event(4);
    event[0] = type;
    event[1] = node;
    event[2] = g;
    event[3] = h;
    eventLog->push_back(event);
}

SearchResult search(const Graph &graph, int start, const vector<bool> &isGoal) {
    const int size = graph.size();
    vector<double> best(size, INF);
    vector<int> parent(size, -1);
    vector<bool> closed(size, false);
    OpenList open;

    best[start] = 0.0;
    open.push(start, graph.vertexOf(start), 0.0, graph.h[start]);
    record(EVENT_PUSH, start, 0.0, graph.h[start]);
    expandedCount = 0;

    SearchResult result;
    result.found = false;

    while (!open.empty()) {
        OpenEntry current = open.pop();
        int u = current.node;
        if (closed[u] || current.g > best[u] + EPS) continue;
        closed[u] = true;
        ++expandedCount;
        record(EVENT_EXPAND, u, current.g, current.h);

        if (isGoal[u]) {
            for (int v = u; v != -1; v = parent[v]) {
                result.nodes.push_back(v);
                result.g.push_back(best[v]);
            }
            reverse(result.nodes.begin(), result.nodes.end());
            reverse(result.g.begin(), result.g.end());
            result.found = true;
            return result;
        }

        for (size_t i = 0; i < graph.adj[u].size(); ++i) {
            const Edge &edge = graph.adj[u][i];
            if (closed[edge.to]) continue;
            double candidate = best[u] + edge.cost;
            if (candidate < best[edge.to] - EPS) {
                best[edge.to] = candidate;
                parent[edge.to] = u;
                open.push(edge.to, graph.vertexOf(edge.to), candidate, graph.h[edge.to]);
                record(EVENT_PUSH, edge.to, candidate, graph.h[edge.to]);
            }
        }
    }
    return result;
}

SearchResult search(const Graph &graph, int start, int goal) {
    vector<bool> isGoal(graph.size(), false);
    isGoal[goal] = true;
    return search(graph, start, isGoal);
}

PathNode *makeNode(const string &name, double g, double h) {
    PathNode *node = new PathNode;
    node->name = name;
    node->g = g;
    node->h = h;
    node->f = g + h;
    node->next = nullptr;
    node->pSafe = 1.0;
    return node;
}

PathNode *toLinkedList(const SearchResult &result, const Graph &graph,
                       const vector<string> &labels, size_t first = 0) {
    PathNode *head = nullptr;
    PathNode *tail = nullptr;
    for (size_t i = first; i < result.nodes.size(); ++i) {
        PathNode *node = makeNode(labels[i], result.g[i], graph.h[result.nodes[i]]);
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
    }
    return head;
}

enum Metric { MANHATTAN, EUCLIDEAN, CHEBYSHEV, INVALID_METRIC };

double metricDistance(Metric metric, double dx, double dy, double dz = 0.0) {
    dx = fabs(dx);
    dy = fabs(dy);
    dz = fabs(dz);
    switch (metric) {
        case MANHATTAN: return dx + dy + dz;
        case EUCLIDEAN: return sqrt(dx * dx + dy * dy + dz * dz);
        case CHEBYSHEV: return max(dx, max(dy, dz));
        default: return 0.0;
    }
}

Metric metricFromMode(int mode, Metric mode1, Metric mode2, Metric mode3 = INVALID_METRIC) {
    if (mode == 1) return mode1;
    if (mode == 2) return mode2;
    if (mode == 3) return mode3;
    return INVALID_METRIC;
}

bool inRange(int value, int low, int high) {
    return value >= low && value < high;
}

vector<int> hopsToGoal(const Graph &graph, int goal) {
    const int size = graph.size();
    vector<vector<int> > incoming(size);
    for (int u = 0; u < size; ++u) {
        for (size_t i = 0; i < graph.adj[u].size(); ++i) {
            incoming[graph.adj[u][i].to].push_back(u);
        }
    }

    vector<int> hops(size, -1);
    vector<int> queue(1, goal);
    hops[goal] = 0;
    for (size_t head = 0; head < queue.size(); ++head) {
        int v = queue[head];
        for (size_t i = 0; i < incoming[v].size(); ++i) {
            int u = incoming[v][i];
            if (hops[u] == -1) {
                hops[u] = hops[v] + 1;
                queue.push_back(u);
            }
        }
    }
    return hops;
}

string pointLabel(const int *coords, int dimensions) {
    string label = "(";
    for (int i = 0; i < dimensions; ++i) {
        if (i > 0) label += ",";
        label += to_string(coords[i]);
    }
    return label + ")";
}

const int OBSTACLE = 1;
const int SWAMP = 2;

struct Direction {
    int dx;
    int dy;
    const char *label;
};

const Direction DIRECTIONS[8] = {
    {-1, 0, "Up"},       {1, 0, "Down"},      {0, -1, "Left"},      {0, 1, "Right"},
    {-1, -1, "Up-Left"}, {-1, 1, "Up-Right"}, {1, -1, "Down-Left"}, {1, 1, "Down-Right"}};

bool isDiagonal(const Direction &d) {
    return d.dx != 0 && d.dy != 0;
}

struct GridShape {
    int m;
    int n;

    bool valid() const { return m > 0 && n > 0 && m <= MAX_NODES && n <= MAX_NODES; }
    bool contains(int x, int y) const { return inRange(x, 0, m) && inRange(y, 0, n); }
    int id(int x, int y) const { return x * n + y; }
    int row(int id) const { return id / n; }
    int col(int id) const { return id % n; }
    int cells() const { return m * n; }
};

int directionIndex(const GridShape &grid, int from, int to) {
    int dx = grid.row(to) - grid.row(from);
    int dy = grid.col(to) - grid.col(from);
    for (int i = 0; i < 8; ++i) {
        if (DIRECTIONS[i].dx == dx && DIRECTIONS[i].dy == dy) return i;
    }
    return -1;
}

vector<string> moveLabels(const GridShape &grid, const vector<int> &cells) {
    vector<string> labels(cells.size());
    for (size_t i = 1; i < cells.size(); ++i) {
        labels[i] = DIRECTIONS[directionIndex(grid, cells[i - 1], cells[i])].label;
    }
    return labels;
}

double terrainCost(int cell) {
    return cell == SWAMP ? 2.0 : 1.0;
}

}

PathNode *findMeshPath(double weightMatrix[100][100], int startNode, int goalNode) {
    using namespace astar;
    if (!inRange(startNode, 0, MAX_NODES) || !inRange(goalNode, 0, MAX_NODES)) return nullptr;

    vector<int> degree(MAX_NODES, 0);
    double minLatency = INF;
    for (int u = 0; u < MAX_NODES; ++u) {
        for (int v = 0; v < MAX_NODES; ++v) {
            if (u == v) continue;
            if (weightMatrix[u][v] > 0 || weightMatrix[v][u] > 0) ++degree[u];
            if (weightMatrix[u][v] > 0) minLatency = min(minLatency, weightMatrix[u][v]);
        }
    }

    Graph graph(MAX_NODES);
    for (int u = 0; u < MAX_NODES; ++u) {
        for (int v = 0; v < MAX_NODES; ++v) {
            if (u != v && weightMatrix[u][v] > 0) {
                graph.addEdge(u, v, weightMatrix[u][v] + 0.1 * degree[v]);
            }
        }
    }

    vector<int> hops = hopsToGoal(graph, goalNode);
    if (hops[startNode] == -1) return nullptr;
    for (int v = 0; v < MAX_NODES; ++v) {
        graph.h[v] = hops[v] == -1 ? INF : hops[v] * minLatency;
    }

    SearchResult result = search(graph, startNode, goalNode);
    if (!result.found) return nullptr;

    vector<string> labels;
    for (size_t i = 0; i < result.nodes.size(); ++i) labels.push_back(to_string(result.nodes[i]));
    return toLinkedList(result, graph, labels);
}

PathNode *findAUVPath(double weightMatrix[100][100], int coords[100][3],
                      int startPoint, int goalPoint, int mode) {
    using namespace astar;
    Metric metric = metricFromMode(mode, MANHATTAN, EUCLIDEAN, CHEBYSHEV);
    if (metric == INVALID_METRIC) return nullptr;
    if (!inRange(startPoint, 0, MAX_NODES) || !inRange(goalPoint, 0, MAX_NODES)) return nullptr;

    Graph graph(MAX_NODES);
    for (int u = 0; u < MAX_NODES; ++u) {
        for (int v = 0; v < MAX_NODES; ++v) {
            if (u == v || weightMatrix[u][v] <= 0) continue;
            double depthChange = fabs(static_cast<double>(coords[v][2] - coords[u][2]));
            graph.addEdge(u, v, weightMatrix[u][v] * (1.0 + depthChange / 100.0));
        }
        graph.h[u] = metricDistance(metric, coords[u][0] - coords[goalPoint][0],
                              coords[u][1] - coords[goalPoint][1],
                              coords[u][2] - coords[goalPoint][2]);
    }

    SearchResult result = search(graph, startPoint, goalPoint);
    if (!result.found) return nullptr;

    vector<string> labels;
    for (size_t i = 0; i < result.nodes.size(); ++i) labels.push_back(pointLabel(coords[result.nodes[i]], 3));
    return toLinkedList(result, graph, labels);
}

PathNode *findProbabilisticPath(double distMatrix[100][100], double riskMatrix[100][100],
                                int coords[100][2], int startPoint, int goalPoint,
                                double lambda, int mode) {
    using namespace astar;
    Metric metric = metricFromMode(mode, MANHATTAN, EUCLIDEAN);
    if (metric == INVALID_METRIC) return nullptr;
    if (!inRange(startPoint, 0, MAX_NODES) || !inRange(goalPoint, 0, MAX_NODES)) return nullptr;

    Graph graph(MAX_NODES);
    for (int u = 0; u < MAX_NODES; ++u) {
        for (int v = 0; v < MAX_NODES; ++v) {
            if (u == v || distMatrix[u][v] <= 0) continue;
            graph.addEdge(u, v, distMatrix[u][v] + lambda * riskMatrix[u][v]);
        }
        graph.h[u] = metricDistance(metric, coords[u][0] - coords[goalPoint][0],
                              coords[u][1] - coords[goalPoint][1]);
    }

    SearchResult result = search(graph, startPoint, goalPoint);
    if (!result.found) return nullptr;

    vector<string> labels;
    for (size_t i = 0; i < result.nodes.size(); ++i) labels.push_back(pointLabel(coords[result.nodes[i]], 2));
    PathNode *head = toLinkedList(result, graph, labels);

    double survival = 1.0;
    PathNode *node = head;
    for (size_t i = 0; i < result.nodes.size(); ++i, node = node->next) {
        if (i > 0) survival *= 1.0 - riskMatrix[result.nodes[i - 1]][result.nodes[i]];
        node->pSafe = survival;
    }
    return head;
}

PathNode *findGamePath(int mapGrid[100][100], int m, int n, int startX, int startY,
                       int goalX, int goalY, int mode) {
    using namespace astar;
    Metric metric = metricFromMode(mode, MANHATTAN, CHEBYSHEV);
    GridShape grid = {m, n};
    if (metric == INVALID_METRIC || !grid.valid()) return nullptr;
    if (!grid.contains(startX, startY) || !grid.contains(goalX, goalY)) return nullptr;
    if (mapGrid[startX][startY] == OBSTACLE || mapGrid[goalX][goalY] == OBSTACLE) return nullptr;
    if (startX == goalX && startY == goalY) return nullptr;

    Graph graph(grid.cells());
    for (int x = 0; x < m; ++x) {
        for (int y = 0; y < n; ++y) {
            int u = grid.id(x, y);
            graph.h[u] = metricDistance(metric, x - goalX, y - goalY);
            if (mapGrid[x][y] == OBSTACLE) continue;

            for (int i = 0; i < 8; ++i) {
                const Direction &d = DIRECTIONS[i];
                int nx = x + d.dx;
                int ny = y + d.dy;
                if (!grid.contains(nx, ny) || mapGrid[nx][ny] == OBSTACLE) continue;
                if (isDiagonal(d) && (mapGrid[nx][y] == OBSTACLE || mapGrid[x][ny] == OBSTACLE)) continue;
                double cost = terrainCost(mapGrid[nx][ny]) * (isDiagonal(d) ? 1.5 : 1.0);
                graph.addEdge(u, grid.id(nx, ny), cost);
            }
        }
    }

    SearchResult result = search(graph, grid.id(startX, startY), grid.id(goalX, goalY));
    if (!result.found) return nullptr;
    return toLinkedList(result, graph, moveLabels(grid, result.nodes), 1);
}

PathNode *findPCBPath(int pcbGrid[100][100], int m, int n, int startX, int startY,
                      int exitX, int exitY, double weightMatrix[100][100], int mode) {
    using namespace astar;
    const double STRAIGHT = 1.0;
    const double DIAGONAL = 1.5;
    const double BEND_PENALTY = 0.5;
    const int NO_DIRECTION = 8;
    const int STATES_PER_CELL = 9;

    for (int i = 0; i < MAX_NODES; ++i) {
        for (int j = 0; j < MAX_NODES; ++j) weightMatrix[i][j] = 0.0;
    }

    GridShape grid = {m, n};
    if (!grid.valid() || grid.cells() > MAX_NODES) return nullptr;

    for (int x = 0; x < m; ++x) {
        for (int y = 0; y < n; ++y) {
            if (pcbGrid[x][y] == OBSTACLE) continue;
            for (int d = 0; d < 8; ++d) {
                int nx = x + DIRECTIONS[d].dx;
                int ny = y + DIRECTIONS[d].dy;
                if (!grid.contains(nx, ny) || pcbGrid[nx][ny] == OBSTACLE) continue;
                weightMatrix[grid.id(x, y)][grid.id(nx, ny)] = isDiagonal(DIRECTIONS[d]) ? DIAGONAL : STRAIGHT;
            }
        }
    }

    Metric metric = metricFromMode(mode, MANHATTAN, CHEBYSHEV);
    if (metric == INVALID_METRIC) return nullptr;
    if (!grid.contains(startX, startY) || !grid.contains(exitX, exitY)) return nullptr;
    if (pcbGrid[startX][startY] == OBSTACLE || pcbGrid[exitX][exitY] == OBSTACLE) return nullptr;
    if (startX == exitX && startY == exitY) return nullptr;

    Graph graph(grid.cells() * STATES_PER_CELL, STATES_PER_CELL);
    vector<bool> isGoal(graph.size(), false);
    for (int u = 0; u < grid.cells(); ++u) {
        double h = metricDistance(metric, grid.row(u) - exitX, grid.col(u) - exitY);
        for (int incoming = 0; incoming < STATES_PER_CELL; ++incoming) {
            int state = u * STATES_PER_CELL + incoming;
            graph.h[state] = h;
            isGoal[state] = u == grid.id(exitX, exitY);
            for (int d = 0; d < 8; ++d) {
                int vx = grid.row(u) + DIRECTIONS[d].dx;
                int vy = grid.col(u) + DIRECTIONS[d].dy;
                if (!grid.contains(vx, vy)) continue;
                int v = grid.id(vx, vy);
                if (weightMatrix[u][v] <= 0) continue;
                bool bends = incoming != NO_DIRECTION && incoming != d;
                graph.addEdge(state, v * STATES_PER_CELL + d, weightMatrix[u][v] + (bends ? BEND_PENALTY : 0.0));
            }
        }
    }

    int startState = grid.id(startX, startY) * STATES_PER_CELL + NO_DIRECTION;
    SearchResult result = search(graph, startState, isGoal);
    if (!result.found) return nullptr;

    vector<int> cells;
    for (size_t i = 0; i < result.nodes.size(); ++i) cells.push_back(result.nodes[i] / STATES_PER_CELL);
    return toLinkedList(result, graph, moveLabels(grid, cells), 1);
}
