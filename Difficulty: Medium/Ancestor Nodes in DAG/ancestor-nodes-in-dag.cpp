#include <vector>
#include <queue>
#include <set>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> findAncestors(vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());
        vector<int> indegree(n, 0);

        for (int u = 0; u < n; ++u) {
            for (int v : adj[u]) {
                indegree[v]++;
            }
        }

        queue<int> q;
        for (int i = 0; i < n; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<set<int>> ancestorSets(n);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int v : adj[u]) {
                // u is a direct parent (and therefore an ancestor) of v
                ancestorSets[v].insert(u);

                // Every ancestor of u is also an ancestor of v
                ancestorSets[v].insert(ancestorSets[u].begin(), ancestorSets[u].end());

                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        vector<vector<int>> result(n);
        for (int i = 0; i < n; ++i) {
            result[i].assign(ancestorSets[i].begin(), ancestorSets[i].end());
        }

        return result;
    }
};