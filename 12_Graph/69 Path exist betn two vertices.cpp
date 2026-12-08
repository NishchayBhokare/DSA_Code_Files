class Solution {
  public:
    bool dfs(int node, int targetNode, vector<vector<int>>&adj, vector<int>&visited){
        
        if(node == targetNode) return true;
        
        visited[node]=1;
        
        
        for(auto nbr:adj[node]){
            
            if(!visited[nbr]){
                
                if(dfs(nbr,targetNode,adj,visited)) return true;
            }
        }
        
        
        
        return false;
    }
  
  
    bool checkPath(vector<vector<int>> &adj, int u, int v) {

        
        int n = adj.size();
        vector<int>visited(n,0);
        
        return dfs(u,v,adj,visited);
    }
};