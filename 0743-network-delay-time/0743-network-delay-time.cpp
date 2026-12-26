
class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        unordered_map<int,vector<pair<int, int>>> adj(n + 1);
        vector<int> dist(n + 1, INT_MAX);
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
        pq.push({0, k});
        dist[k] = 0;
        for(auto &t : times) {
            int u = t[0];
            int v = t[1];
            int w = t[2];
            adj[u].push_back({v, w});
        }
        
        while(!pq.empty()) {
            int d = pq.top().first;
            int node = pq.top().second;
            pq.pop();
            // Visit neighbours
            for(auto &it : adj[node]) {
                int neighbour = it.first;
                int weight = it.second;
                // Relaxation
                if(d + weight < dist[neighbour]) {
                    dist[neighbour] = d + weight;
                    pq.push({dist[neighbour], neighbour});
                }
            }
        }
        int ans = 0;
        for(int i = 1; i <= n; i++) {
            if(dist[i] == INT_MAX)
                return -1;
            ans = max(ans, dist[i]);
        }
        return ans;
    }
};
