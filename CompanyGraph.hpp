#ifndef COMPANY_GRAPH_HPP
#define COMPANY_GRAPH_HPP
#include <vector>
#include <queue>
class CompanyGraph {
    int n;
    std::vector<std::vector<int>> adj;

public:
    CompanyGraph(int N)
      : n(N), adj(N)
    {}
    void addEdge(int u, int v) {
        adj[u].push_back(v);
    }
    int shortestPath(int s, int t) const {
        std::vector<int> dist(n, -1);
        std::queue<int> q;
        dist[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u == t) return dist[u];
            for (int v : adj[u]) {
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    q.push(v);
                }
            }
        }
        return -1;
    }
    const std::vector<int>& neighbors(int u) const {
        return adj[u];
    }
};

#endif 
