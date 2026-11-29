struct PathNode {
    std::string name;
    double f;
    double g;
    double h;
    PathNode *next;
    double pSafe = 1.0;
};

namespace astar {

const double INF = 1e18;
const double EPS = 1e-9;
const int MAX_SIZE = 100;
const int OBSTACLE = 1;

struct Edge {
    int to;
    double cost;
};

struct Graph {
    std::vector<std::vector<Edge> > adj;
    std::vector<double> h;
    int statesPerCell;

    Graph(int size, int statesPerCell) : adj(size), h(size, 0.0), statesPerCell(statesPerCell) {}

    int size() const { return static_cast<int>(adj.size()); }
    int cellOf(int node) const { return node / statesPerCell; }

    void addEdge(int from, int to, double cost) {
        Edge edge = {to, cost};
        adj[from].push_back(edge);
    }
};

struct OpenEntry {
    double f;
    double g;
    int cell;
    long order;
    int node;
};

struct OpenEntryGreater {
    bool operator()(const OpenEntry &a, const OpenEntry &b) const {
        if (std::fabs(a.f - b.f) > EPS) return a.f > b.f;
        if (a.cell != b.cell) return a.cell > b.cell;
        return a.order < b.order;
    }
};

struct SearchResult {
    bool found;
    std::vector<int> nodes;
    std::vector<double> g;
};

SearchResult search(const Graph &graph, int start, const std::vector<bool> &isGoal) {
    const int size = graph.size();
    std::vector<double> best(size, INF);
    std::vector<int> parent(size, -1);
    std::vector<bool> closed(size, false);
    std::vector<OpenEntry> open;
    long counter = 0;

    best[start] = 0.0;
    OpenEntry first = {graph.h[start], 0.0, graph.cellOf(start), counter++, start};
    open.push_back(first);

    SearchResult result;
    result.found = false;

    while (!open.empty()) {
        std::pop_heap(open.begin(), open.end(), OpenEntryGreater());
        OpenEntry current = open.back();
        open.pop_back();
        int u = current.node;
        if (closed[u] || current.g > best[u] + EPS) continue;
        closed[u] = true;

        if (isGoal[u]) {
            for (int v = u; v != -1; v = parent[v]) {
                result.nodes.push_back(v);
                result.g.push_back(best[v]);
            }
            std::reverse(result.nodes.begin(), result.nodes.end());
            std::reverse(result.g.begin(), result.g.end());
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
                OpenEntry next = {candidate + graph.h[edge.to], candidate, graph.cellOf(edge.to), counter++, edge.to};
                open.push_back(next);
                std::push_heap(open.begin(), open.end(), OpenEntryGreater());
            }
        }
    }
    return result;
}

struct Direction {
    int dx;
    int dy;
    const char *label;
};

const Direction DIRECTIONS[8] = {
    {-1, 0, "Up"},       {1, 0, "Down"},      {0, -1, "Left"},      {0, 1, "Right"},
    {-1, -1, "Up-Left"}, {-1, 1, "Up-Right"}, {1, -1, "Down-Left"}, {1, 1, "Down-Right"}};

bool isDiagonal(int d) {
    return DIRECTIONS[d].dx != 0 && DIRECTIONS[d].dy != 0;
}

double gridHeuristic(int mode, int dx, int dy) {
    dx = std::abs(dx);
    dy = std::abs(dy);
    return mode == 1 ? dx + dy : std::max(dx, dy);
}

PathNode *movesToList(const SearchResult &result, const Graph &graph, const std::vector<int> &moves) {
    PathNode *head = nullptr;
    PathNode *tail = nullptr;
    for (size_t i = 1; i < result.nodes.size(); ++i) {
        PathNode *node = new PathNode;
        node->name = DIRECTIONS[moves[i]].label;
        node->g = result.g[i];
        node->h = graph.h[result.nodes[i]];
        node->f = node->g + node->h;
        node->next = nullptr;
        if (head == nullptr) head = node;
        else tail->next = node;
        tail = node;
    }
    return head;
}

}

PathNode *findPCBPath(int pcbGrid[100][100], int m, int n, int startX, int startY,
                      int exitX, int exitY, double weightMatrix[100][100], int mode) {
    using namespace astar;
    const double BEND_PENALTY = 0.5;
    const int NO_DIRECTION = 8;
    const int STATES = 9;

    for (int i = 0; i < MAX_SIZE; ++i) {
        for (int j = 0; j < MAX_SIZE; ++j) weightMatrix[i][j] = 0.0;
    }
    if (m <= 0 || n <= 0 || m * n > MAX_SIZE) return nullptr;

    for (int x = 0; x < m; ++x) {
        for (int y = 0; y < n; ++y) {
            if (pcbGrid[x][y] == OBSTACLE) continue;
            for (int d = 0; d < 8; ++d) {
                int nx = x + DIRECTIONS[d].dx;
                int ny = y + DIRECTIONS[d].dy;
                if (nx < 0 || nx >= m || ny < 0 || ny >= n || pcbGrid[nx][ny] == OBSTACLE) continue;
                weightMatrix[x * n + y][nx * n + ny] = isDiagonal(d) ? 1.5 : 1.0;
            }
        }
    }

    if (mode != 1 && mode != 2) return nullptr;
    if (startX < 0 || startX >= m || startY < 0 || startY >= n) return nullptr;
    if (exitX < 0 || exitX >= m || exitY < 0 || exitY >= n) return nullptr;
    if (pcbGrid[startX][startY] == OBSTACLE || pcbGrid[exitX][exitY] == OBSTACLE) return nullptr;
    if (startX == exitX && startY == exitY) return nullptr;

    Graph graph(m * n * STATES, STATES);
    std::vector<bool> isGoal(graph.size(), false);
    for (int u = 0; u < m * n; ++u) {
        int x = u / n;
        int y = u % n;
        double h = gridHeuristic(mode, x - exitX, y - exitY);
        for (int incoming = 0; incoming < STATES; ++incoming) {
            int state = u * STATES + incoming;
            graph.h[state] = h;
            isGoal[state] = x == exitX && y == exitY;
            for (int d = 0; d < 8; ++d) {
                int nx = x + DIRECTIONS[d].dx;
                int ny = y + DIRECTIONS[d].dy;
                if (nx < 0 || nx >= m || ny < 0 || ny >= n) continue;
                int v = nx * n + ny;
                if (weightMatrix[u][v] <= 0) continue;
                bool bends = incoming != NO_DIRECTION && incoming != d;
                graph.addEdge(state, v * STATES + d, weightMatrix[u][v] + (bends ? BEND_PENALTY : 0.0));
            }
        }
    }

    SearchResult result = astar::search(graph, (startX * n + startY) * STATES + NO_DIRECTION, isGoal);
    if (!result.found) return nullptr;

    std::vector<int> moves(result.nodes.size(), -1);
    for (size_t i = 1; i < result.nodes.size(); ++i) moves[i] = result.nodes[i] % STATES;
    return movesToList(result, graph, moves);
}
