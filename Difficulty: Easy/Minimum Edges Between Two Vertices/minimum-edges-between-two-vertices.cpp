#include <queue>
#include <utility>
#include <vector>
using namespace std;

class Solution {
  public:
    int minEdges(vector<vector<int>> &adj, int u, int v) {
        if (u == v) return 0;

        int n = static_cast<int>(adj.size());
        vector<bool> visited(n, false);
        queue<pair<int, int>> q;

        visited[u] = true;
        q.push({u, 0});

        while (!q.empty()) {
            auto [curr, edges] = q.front();
            q.pop();

            for (int nxt : adj[curr]) {
                if (nxt == v) {
                    return edges + 1;
                }
                if (!visited[nxt]) {
                    visited[nxt] = true;
                    q.push({nxt, edges + 1});
                }
            }
        }

        return -1;
    }
};