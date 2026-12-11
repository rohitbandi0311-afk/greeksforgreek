#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Solution {
private:
    pair<int, int> bfsFarthest(int start, const vector<vector<int>>& adj) {
        int n = static_cast<int>(adj.size());
        vector<int> dist(n, -1);
        queue<int> q;

        dist[start] = 0;
        q.push(start);

        int farthestNode = start;
        int maxDist = 0;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            if (dist[curr] > maxDist) {
                maxDist = dist[curr];
                farthestNode = curr;
            }

            for (int nxt : adj[curr]) {
                if (dist[nxt] == -1) {
                    dist[nxt] = dist[curr] + 1;
                    q.push(nxt);
                }
            }
        }

        return {farthestNode, maxDist};
    }

public:
    int diameter(vector<vector<int>>& adj) {
        if (adj.empty()) return 0;

        // First BFS from node 0 to find one endpoint of a longest path
        auto [endpoint, _] = bfsFarthest(0, adj);

        // Second BFS from that endpoint to get the exact diameter (in edges)
        auto [__, diam] = bfsFarthest(endpoint, adj);

        return diam;
    }
};