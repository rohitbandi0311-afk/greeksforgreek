class Solution {
private:
    bool dfs(int node, int parent, const vector<vector<int>>& adj, vector<bool>& visited) {
        visited[node] = true;

        for (int neighbor : adj[node]) {
            if (!visited[neighbor]) {
                if (dfs(neighbor, node, adj, visited)) {
                    return true;
                }
            } else if (neighbor != parent) {
                // Visited neighbor that is not the immediate parent indicates a cycle
                return true;
            }
        }

        return false;
    }

public:
    bool isCycle(vector<vector<int>>& adj) {
        int V = static_cast<int>(adj.size());
        vector<bool> visited(V, false);

        for (int i = 0; i < V; ++i) {
            if (!visited[i]) {
                if (dfs(i, -1, adj, visited)) {
                    return true;
                }
            }
        }

        return false;
    }
};