class Solution {
private:
    static constexpr long long MOD = 1000000007LL;

    long long dfs(int curr, int dest, const vector<vector<int>>& adj, vector<long long>& dp) {
        if (curr == dest) {
            return 1LL;
        }
        if (dp[curr] != -1LL) {
            return dp[curr];
        }

        long long totalPaths = 0LL;
        for (int nxt : adj[curr]) {
            totalPaths = (totalPaths + dfs(nxt, dest, adj, dp)) % MOD;
        }

        return dp[curr] = totalPaths;
    }

public:
    int countPaths(vector<vector<int>>& adj, int u, int v) {
        int n = static_cast<int>(adj.size());
        vector<long long> dp(n, -1LL);
        return static_cast<int>(dfs(u, v, adj, dp));
    }
};