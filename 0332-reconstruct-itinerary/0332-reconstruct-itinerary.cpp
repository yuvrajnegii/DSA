class Solution {
public:
    unordered_map<string, priority_queue<string, vector<string>, greater<string>>> adj;
    vector<string>ans;
    void dfs(string& s){
        while(!adj[s].empty()){
            string neigh=adj[s].top();
            adj[s].pop();
            dfs(neigh);
        }
        ans.push_back(s);
    }
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        for(auto &ticket : tickets)
            adj[ticket[0]].push(ticket[1]);
            string s="JFK";
        dfs(s);
        reverse(ans.begin(), ans.end());
        return ans;
    }
};