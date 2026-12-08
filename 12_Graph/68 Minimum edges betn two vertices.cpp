class Solution {
  public:
    int minEdges(vector<vector<int>> &adj, int u, int v) {
        // code here
        
        
        int n = adj.size();
        vector<int>visited(n,0);
        
        queue<pair<int,int>>q;
        q.push({u,0});
        visited[u]=1;
        
        while(!q.empty()){
            
            int node = q.front().first;
            int dist = q.front().second;
            q.pop();
            
            if(node == v) return dist;
            
            
            for(auto nbr:adj[node]){
                
                if(!visited[nbr]){
                    q.push({nbr,dist+1});
                    visited[nbr]=1;
                }
            }
        }
        
        
        return -1;
    }
};