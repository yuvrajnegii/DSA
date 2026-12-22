class Solution {
public:
    vector<vector<int>>direction = {{0,1},{0,-1},{1,0},{-1,0}};
    void dfs(vector<vector<char>>& board,int i,int j,vector<vector<bool>>& visited){
        if(i < 0 || i >= board.size() || j < 0 || j >= board[0].size()) return;
        if(visited[i][j] || board[i][j] != 'O') return;
        visited[i][j] = true;
        for(auto &dir : direction){
            int i_=i+dir[0];
            int j_=j+dir[1];
            dfs(board,i_,j_,visited);
        }
    }
    void solve(vector<vector<char>>& board) {
        int m = board.size();
        int n = board[0].size();
        vector<vector<bool>>visited(m,vector<bool>(n,false));
        //first and last row
        for(int j = 0; j < n ; j ++){
            dfs(board,0,j,visited);
            dfs(board,m-1,j,visited);
        }
        //first column and last column
        for(int i = 0; i < m ; i ++){
            dfs(board,i,0,visited);
            dfs(board,i,n-1,visited);
        }
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(!visited[i][j] && board[i][j] == 'O')
                board[i][j]='X';
            }
        }
    }
};