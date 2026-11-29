#include <iostream>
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
        if (fabs(a.f - b.f) > EPS) return a.f > b.f;
        if (a.vertex != b.vertex) return a.vertex > b.vertex;
        return a.order < b.order;
    }
};

struct SearchResult {
    bool found;
    vector<int> nodes;
    vector<double> g;
};

SearchResult search(const Graph &graph, int start, int goal) {
    const int size = graph.size();
    vector<double> best(size, INF);
    vector<int> parent(size, -1);
    vector<bool> closed(size, false);
    vector<OpenEntry> open;
    long counter = 0;

    best[start] = 0.0;
    OpenEntry first = {graph.h[start], 0.0, start, counter++};
    open.push_back(first);

    SearchResult result;
    result.found = false;

    while (!open.empty()) {
        pop_heap(open.begin(), open.end(), OpenEntryGreater());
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
                OpenEntry next = {candidate + graph.h[edge.to], candidate, edge.to, counter++};
                open.push_back(next);
                push_heap(open.begin(), open.end(), OpenEntryGreater());
            }
        }
    }
    return result;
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
    vector<int> pending(1, goal);
    hops[goal] = 0;
    for (size_t head = 0; head < pending.size(); ++head) {
        int v = pending[head];
        for (size_t i = 0; i < incoming[v].size(); ++i) {
            int u = incoming[v][i];
            if (hops[u] == -1) {
                hops[u] = hops[v] + 1;
                pending.push_back(u);
            }
        }
    }
    return hops;
}

}

PathNode *findMeshPath(double weightMatrix[100][100], int startNode, int goalNode) {
    using namespace astar;
    if (startNode < 0 || startNode >= MAX_NODES || goalNode < 0 || goalNode >= MAX_NODES) return nullptr;

    vector<int> degree(MAX_NODES, 0);
    double minLatency = INF;
    for (int u = 0; u < MAX_NODES; ++u) {
        for (int v = 0; v < MAX_NODES; ++v) {
            if (u == v || weightMatrix[u][v] <= 0) continue;
            ++degree[u];
            minLatency = min(minLatency, weightMatrix[u][v]);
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

    PathNode *head = nullptr;
    PathNode *tail = nullptr;
    for (size_t i = 0; i < result.nodes.size(); ++i) {
        PathNode *node = new PathNode;
        node->name = to_string(result.nodes[i]);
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
