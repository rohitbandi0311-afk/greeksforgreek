class Solution {
private:
    void dfs(int node, vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;
        for (int nxt : adj[node]) {
            if (!visited[nxt]) {
                dfs(nxt, adj, visited);
            }
        }
    }

public:
    int isEulerCircuit(vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());
        int oddCount = 0;
        int start = -1;

        for (int i = 0; i < n; ++i) {
            if (adj[i].size() % 2 != 0) {
                ++oddCount;
            }
            if (!adj[i].empty() && start == -1) {
                start = i;
            }
        }

        // Graph has no edges
        if (start == -1) {
            return 2;
        }

        vector<bool> visited(n, false);
        dfs(start, adj, visited);

        // Ensure all vertices with edges belong to the same connected component
        for (int i = 0; i < n; ++i) {
            if (!adj[i].empty() && !visited[i]) {
                return 0;
            }
        }

        if (oddCount == 0) return 2;
        if (oddCount == 2) return 1;
        return 0;
    }
};