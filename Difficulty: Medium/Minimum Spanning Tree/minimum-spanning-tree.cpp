class Solution {
public:
    int primMST(vector<vector<vector<int>>>& adj) {
        int V = adj.size();
        vector<bool> visited(V, false);

        // Min-heap storing {edge_weight, vertex}
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

        // Start from vertex 0 with weight 0
        pq.push({0, 0});
        int mstWeight = 0;

        while (!pq.empty()) {
            auto [weight, u] = pq.top();
            pq.pop();

            // Skip if vertex u is already included in the MST
            if (visited[u]) {
                continue;
            }

            visited[u] = true;
            mstWeight += weight;

            // Explore all adjacent vertices
            for (const auto& edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];

                if (!visited[v]) {
                    pq.push({w, v});
                }
            }
        }

        return mstWeight;
    }
};