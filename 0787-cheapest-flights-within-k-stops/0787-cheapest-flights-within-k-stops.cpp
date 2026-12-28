class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights,int src, int dst, int k) {
        vector<int> dist(n, INT_MAX);
        unordered_map<int,vector<pair<int,int>>>adj;
        for(auto &vec : flights){
            int u=vec[0];
            int v=vec[1];
            int cost=vec[2];
            adj[u].push_back({v,cost});
        }
        //bfs
        queue<pair<int,int>>que;
        que.push({src,0});
        dist[src]=0;
        int steps=0;
        while(!que.empty() && steps <= k){
            int N=que.size();
            while(N--){
                int u=que.front().first;
                int d=que.front().second;
                que.pop();
                for(auto &p : adj[u]){
                    int v=p.first;
                    int cost=p.second;
                    if(dist[v] > d + cost){
                        dist[v]=d+cost;
                        que.push({v,d+cost});
                    }
                }
            }
            steps++;
        }
        return dist[dst] == INT_MAX ? -1:dist[dst];
    }
};
/*/without queue

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights,
                          int src, int dst, int k) {

        vector<int> dist(n, INT_MAX);
        dist[src] = 0;

        for (int i = 0; i <= k; i++) {

            vector<int> temp = dist;

            for (auto &f : flights) {

                int u = f[0];
                int v = f[1];
                int price = f[2];

                if (dist[u] != INT_MAX &&
                    dist[u] + price < temp[v]) {

                    temp[v] = dist[u] + price;
                }
            }

            dist = temp;
        }

        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};
/*/