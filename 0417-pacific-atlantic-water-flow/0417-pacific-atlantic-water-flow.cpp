class Solution {
public:
    vector<vector<int>>direction = {{0,1},{0,-1},{1,0},{-1,0}};
    void dfs(vector<vector<int>>& heights,int i, int j,int prev,vector<vector<bool>>& visited){
        if(i < 0 || i >= heights.size() || j < 0 || j >= heights[0].size())
            return ;
        if(heights[i][j] < prev || visited[i][j])
            return;
        visited[i][j]=true;
        for(auto &dir : direction){
            int i_=i+dir[0];
            int j_=j+dir[1];
            dfs(heights,i_,j_,heights[i][j],visited);
        }
    }

    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int m=heights.size();
        int n=heights[0].size();
        vector<vector<bool>> pacificc(m, vector<bool>(n, false));
        vector<vector<bool>> atlantic(m, vector<bool>(n, false));
        vector<vector<int>>result;
        //top row and bottom row
        for(int j = 0; j < n ; j ++){
            dfs(heights,0,j,INT_MIN,pacificc);
            dfs(heights,m-1,j,INT_MIN,atlantic);
        }
        //first column and last column
        for(int i = 0; i < m ; i ++){
            dfs(heights,i,0,INT_MIN,pacificc);
            dfs(heights,i,n-1,INT_MIN,atlantic);
        }
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(pacificc[i][j] && atlantic[i][j])
                    result.push_back({i,j});
            }
        }
        return result;
    }
};