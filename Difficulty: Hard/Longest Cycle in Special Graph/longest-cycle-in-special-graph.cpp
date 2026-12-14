class Solution {
public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());
        vector<bool> visited(n, false);
        int ans = -1;

        for (int start = 0; start < n; ++start) {
            if (visited[start]) continue;

            // Maps node -> step index within the current walk
            unordered_map<int, int> step_index;
            int curr = start;
            int step = 0;

            while (curr != -1 && !visited[curr]) {
                visited[curr] = true;
                step_index[curr] = step++;

                if (adj[curr].empty()) {
                    curr = -1;
                } else {
                    curr = adj[curr][0];
                }
            }

            // If we stopped at a node belonging to THIS walk, we found a cycle
            if (curr != -1 && step_index.count(curr)) {
                ans = max(ans, step - step_index[curr]);
            }
        }

        return ans;
    }
};