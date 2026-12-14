class Solution {
public:
    int reachableRooms(int n, vector<vector<int>>& gates) {
        vector<vector<int>> adj(n + 1), revAdj(n + 1);
        for (const auto& g : gates) {
            int u = g[0], v = g[1];
            adj[u].push_back(v);
            revAdj[v].push_back(u);
        }

        // Kosaraju's algorithm: Step 1 - order by finish time
        vector<int> visited(n + 1, 0), order;
        order.reserve(n);
        auto dfs1 = [&](auto& self, int u) -> void {
            visited[u] = 1;
            for (int v : adj[u]) {
                if (!visited[v]) self(self, v);
            }
            order.push_back(u);
        };
        for (int i = 1; i <= n; ++i) {
            if (!visited[i]) dfs1(dfs1, i);
        }

        // Step 2 - assign SCC IDs on reversed graph
        vector<int> sccId(n + 1, -1), sccSize;
        auto dfs2 = [&](auto& self, int u, int id) -> void {
            sccId[u] = id;
            sccSize[id]++;
            for (int v : revAdj[u]) {
                if (sccId[v] == -1) self(self, v, id);
            }
        };

        int numSCC = 0;
        for (int i = n - 1; i >= 0; --i) {
            int u = order[i];
            if (sccId[u] == -1) {
                sccSize.push_back(0);
                dfs2(dfs2, u, numSCC++);
            }
        }

        // Step 3 - compute out-degree of each SCC in the condensed DAG
        vector<int> outDeg(numSCC, 0);
        vector<unordered_set<int>> dagAdj(numSCC);
        for (int u = 1; u <= n; ++u) {
            int cu = sccId[u];
            for (int v : adj[u]) {
                int cv = sccId[v];
                if (cu != cv && dagAdj[cu].insert(cv).second) {
                    outDeg[cu]++;
                }
            }
        }

        int sinkCount = 0, sinkId = -1;
        for (int c = 0; c < numSCC; ++c) {
            if (outDeg[c] == 0) {
                sinkCount++;
                sinkId = c;
            }
        }

        if (sinkCount != 1) return 0;

        // Step 4 - verify every room can reach the unique sink SCC
        int repNode = -1;
        for (int i = 1; i <= n; ++i) {
            if (sccId[i] == sinkId) {
                repNode = i;
                break;
            }
        }

        vector<int> visRev(n + 1, 0);
        queue<int> q;
        visRev[repNode] = 1;
        q.push(repNode);
        int reachableCount = 0;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            reachableCount++;
            for (int v : revAdj[u]) {
                if (!visRev[v]) {
                    visRev[v] = 1;
                    q.push(v);
                }
            }
        }

        return (reachableCount == n) ? sccSize[sinkId] : 0;
    }
};