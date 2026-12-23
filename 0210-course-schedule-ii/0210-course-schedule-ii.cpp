class Solution {
public:
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
        vector<int> indegree(numCourses, 0);
        vector<vector<int>> adj(numCourses);
        queue<int> q;
        vector<int>ans;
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
        while(!q.empty()){
            int node=q.front();
            q.pop();
            ans.push_back(node);
            for(auto neigh : adj[node]){
                indegree[neigh]--;
                if(indegree[neigh] == 0)
                    q.push(neigh);
            }
        }
        return (ans.size()==numCourses)?ans:vector<int>{};
    }
};