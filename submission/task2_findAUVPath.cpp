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
const int MAX_NODES = 100;

struct Edge {
    int to;
    double cost;
};

struct Graph {
    std::vector<std::vector<Edge> > adj;
    std::vector<double> h;

    explicit Graph(int size) : adj(size), h(size, 0.0) {}

    int size() const { return static_cast<int>(adj.size()); }

    void addEdge(int from, int to, double cost) {
        Edge edge = {to, cost};
        adj[from].push_back(edge);
    }
};

struct OpenEntry {
    double f;
    double g;
    int vertex;
    long order;
};

struct OpenEntryGreater {
    bool operator()(const OpenEntry &a, const OpenEntry &b) const {
        if (std::fabs(a.f - b.f) > EPS) return a.f > b.f;
        if (a.vertex != b.vertex) return a.vertex > b.vertex;
        return a.order < b.order;
    }
};

struct SearchResult {
    bool found;
    std::vector<int> nodes;
    std::vector<double> g;
};

SearchResult search(const Graph &graph, int start, int goal) {
    const int size = graph.size();
    std::vector<double> best(size, INF);
    std::vector<int> parent(size, -1);
    std::vector<bool> closed(size, false);
    std::vector<OpenEntry> open;
    long counter = 0;

    best[start] = 0.0;
    OpenEntry first = {graph.h[start], 0.0, start, counter++};
    open.push_back(first);

    SearchResult result;
    result.found = false;

    while (!open.empty()) {
        std::pop_heap(open.begin(), open.end(), OpenEntryGreater());
        OpenEntry current = open.back();
        open.pop_back();
        int u = current.vertex;
        if (closed[u] || current.g > best[u] + EPS) continue;
        closed[u] = true;

        if (u == goal) {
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
                OpenEntry next = {candidate + graph.h[edge.to], candidate, edge.to, counter++};
                open.push_back(next);
                std::push_heap(open.begin(), open.end(), OpenEntryGreater());
            }
        }
    }
    return result;
}

double spatialHeuristic(int mode, double dx, double dy, double dz) {
    dx = std::fabs(dx);
    dy = std::fabs(dy);
    dz = std::fabs(dz);
    if (mode == 1) return dx + dy + dz;
    if (mode == 2) return std::sqrt(dx * dx + dy * dy + dz * dz);
    return std::max(dx, std::max(dy, dz));
}

std::string stationLabel(const int *point) {
    return "(" + std::to_string(point[0]) + "," + std::to_string(point[1]) + "," +
           std::to_string(point[2]) + ")";
}

}

PathNode *findAUVPath(double weightMatrix[100][100], int coords[100][3],
                      int startPoint, int goalPoint, int mode) {
    using namespace astar;
    if (mode < 1 || mode > 3) return nullptr;
    if (startPoint < 0 || startPoint >= MAX_NODES || goalPoint < 0 || goalPoint >= MAX_NODES) return nullptr;

    Graph graph(MAX_NODES);
    for (int u = 0; u < MAX_NODES; ++u) {
        for (int v = 0; v < MAX_NODES; ++v) {
            if (u == v || weightMatrix[u][v] <= 0) continue;
            double depthChange = std::fabs(static_cast<double>(coords[v][2] - coords[u][2]));
            graph.addEdge(u, v, weightMatrix[u][v] * (1.0 + depthChange / 100.0));
        }
        graph.h[u] = spatialHeuristic(mode, coords[u][0] - coords[goalPoint][0],
                                      coords[u][1] - coords[goalPoint][1],
                                      coords[u][2] - coords[goalPoint][2]);
    }

    SearchResult result = astar::search(graph, startPoint, goalPoint);
    if (!result.found) return nullptr;

    PathNode *head = nullptr;
    PathNode *tail = nullptr;
    for (size_t i = 0; i < result.nodes.size(); ++i) {
        PathNode *node = new PathNode;
        node->name = stationLabel(coords[result.nodes[i]]);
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
