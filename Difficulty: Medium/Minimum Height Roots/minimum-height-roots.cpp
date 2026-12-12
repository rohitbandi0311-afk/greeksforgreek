class Solution {
public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());
        if (n <= 2) {
            vector<int> res(n);
            for (int i = 0; i < n; ++i) {
                res[i] = i;
            }
            return res;
        }

        vector<int> degree(n, 0);
        queue<int> q;

        for (int u = 0; u < n; ++u) {
            degree[u] = static_cast<int>(adj[u].size());
            if (degree[u] == 1) {
                q.push(u);
            }
        }

        int remaining = n;
        while (remaining > 2) {
            int sz = static_cast<int>(q.size());
            remaining -= sz;

            for (int i = 0; i < sz; ++i) {
                int leaf = q.front();
                q.pop();

                for (int neighbor : adj[leaf]) {
                    if (--degree[neighbor] == 1) {
                        q.push(neighbor);
                    }
                }
            }
        }

        vector<int> ans;
        while (!q.empty()) {
            ans.push_back(q.front());
            q.pop();
        }
        return ans;
    }
};