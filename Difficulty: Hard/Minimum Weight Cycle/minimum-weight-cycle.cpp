#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        int n = adj.size();
        const int INF = 1e9;
        int ans = INF;

        // Collect all undirected edges (u, v, w) with u < v
        struct Edge {
            int u, v, w;
        };
        vector<Edge> edges;
        for (int u = 0; u < n; ++u) {
            for (const auto& p : adj[u]) {
                int v = p[0];
                int w = p[1];
                if (u < v) {
                    edges.push_back({u, v, w});
                }
            }
        }

        // For each edge (u, v, w), ignore this direct edge and find shortest path u -> v
        for (const auto& e : edges) {
            int src = e.u;
            int dst = e.v;
            int edgeW = e.w;

            vector<int> dist(n, INF);
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

            dist[src] = 0;
            pq.push({0, src});

            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();

                if (d > dist[u]) continue;
                if (u == dst) break;

                for (const auto& p : adj[u]) {
                    int v = p[0];
                    int w = p[1];

                    // Skip the specific edge (e.u, e.v) being tested
                    if ((u == e.u && v == e.v) || (u == e.v && v == e.u)) {
                        continue;
                    }

                    if (dist[u] + w < dist[v]) {
                        dist[v] = dist[u] + w;
                        pq.push({dist[v], v});
                    }
                }
            }

            if (dist[dst] != INF) {
                ans = min(ans, edgeW + dist[dst]);
            }
        }

        return (ans == INF) ? -1 : ans;
    }
};