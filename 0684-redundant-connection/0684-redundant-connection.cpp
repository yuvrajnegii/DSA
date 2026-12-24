//dsu
class DSU{
    public:
        vector<int>parent;
        vector<int>rank;
    DSU(int n){
        parent.resize(n+1);//1,2,3,4,5,...,n
        rank.resize(n+1);
        for(int i=1;i<=n;i++){
            parent[i]=i;
            rank[i]=0;
        }
    }
    int find(int x){ 
        if(x == parent[x])
            return x; 
        return parent[x] = find(parent[x]);//path compression
    }
    void Union(int x,int y){
        int x_parent=find(x);
        int y_parent=find(y);
        if(x_parent == y_parent)
            return;
        if(rank[x_parent] > rank[y_parent])
            parent[y_parent]=x_parent;
        else if(rank[x_parent] < rank[y_parent])
            parent[x_parent]=y_parent;
        
        else{
            parent[x_parent] = y_parent;//rank same case
            rank[y_parent]++;
        }
    }
};
class Solution {
public:
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        int n=edges.size();
        DSU dsu(n);
        for(auto &edge : edges){
            int u=edge[0];
            int v=edge[1];
            if(dsu.find(u) == dsu.find(v))
                return edge;
            dsu.Union(u,v);
        }
    return {};
    }
};

/*/dfs
class Solution {
public:
    bool dfs(unordered_map<int,vector<int>>& adj,int u, int v, vector<bool>& visited) {
        visited[u] = true;
        if(u == v) return true;
        for(auto &ngbr : adj[u]) {
            if(visited[ngbr]) continue;
            if(dfs(adj, ngbr, v, visited))
                return true;
        }
        return false;
    }
    vector<int> findRedundantConnection(vector<vector<int>>& edges) {
        unordered_map<int,vector<int>> adj;
        int n = edges.size();
        for(int i = 0; i < n; i++) {
            vector<bool> visited(n+1, false);
            int u = edges[i][0];
            int v = edges[i][1];
            if(dfs(adj, u, v, visited)) 
                return edges[i];
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        return {};
    }
};
/*/