class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        vector<int> indegree(numCourses, 0);
        vector<vector<int>> adj(numCourses);
        queue<int> q;
        for(auto &p : prerequisites) {
            int course = p[0];
            int prerequisite = p[1];
            adj[prerequisite].push_back(course);
            indegree[course]++;
        //pushing courses with indegree 0
        }
        for(int i = 0; i < numCourses; i++) {
            if(indegree[i] == 0) 
                q.push(i);
            
        }
        int completed=0;
        while(!q.empty()){
            int node=q.front();
            q.pop();
            completed++;
            for(auto neigh : adj[node]){
                indegree[neigh]--;
                if(indegree[neigh] == 0){
                    q.push(neigh);
                }
            }
        }
        return completed == numCourses;
        
    }
};