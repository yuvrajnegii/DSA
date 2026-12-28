
class Solution {
public:

    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {

        unordered_map<int, vector<pair<int, int>>> adj;

        vector<vector<int>> dist(n, vector<int>(k + 2, INT_MAX));
        dist[src][0] = 0;
        priority_queue<
            tuple<int,int,int>,
            vector<tuple<int,int,int>>,
            greater<tuple<int,int,int>>
        > pq;
        // cost, node, stops
        pq.push({0, src, 0});
        for (auto &a : flights) {
            int u = a[0];
            int v = a[1];
            int w = a[2];
            adj[u].push_back({v, w});
        }
        while (!pq.empty()) {
            auto [cost, node, stops] = pq.top();
            pq.pop();
            if (node == dst)
                return cost;
            if (stops == k + 1)
                continue;
            for (auto it : adj[node]) {
                int neighb = it.first;
                int price = it.second;
                int ncost = cost + price;
                int nstops = stops + 1;
                if (ncost < dist[neighb][nstops]) {
                    dist[neighb][nstops] = ncost;
                    pq.push({ncost, neighb, nstops});
                }
            }
        }
        int ans = INT_MAX;
        for (int i = 0; i <= k + 1; i++)
            ans = min(ans, dist[dst][i]);
        return ans == INT_MAX ? -1 : ans;
    }
};
