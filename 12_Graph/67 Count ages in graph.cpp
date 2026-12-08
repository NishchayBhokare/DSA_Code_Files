class Solution {
  public:

    int countEdges(vector<vector<int>> &adj) {
        // code here
        
        int cnt = 0, n = adj.size();

        for(int i=0; i<n; i++){
            
            for(auto j:adj[i]){
                cnt++;
            }
        }
        
        return cnt/2;
    }
};

// Approach 2: Graph approach. TC-O(V+e) SC-O(E)
class Solution {
public:
    void dfs(int node, vector<vector<int>>& adj,
             vector<int>& vis, int& cnt) {

        vis[node] = 1;

        for(int neigh : adj[node]) {
            cnt++;

            if(!vis[neigh]) {
                dfs(neigh, adj, vis, cnt);
            }
        }
    }

    int countEdges(vector<vector<int>>& adj) {

        int V = adj.size();
        vector<int> vis(V, 0);

        int cnt = 0;

        for(int i = 0; i < V; i++) {
            if(!vis[i]) {
                dfs(i, adj, vis, cnt);
            }
        }

        return cnt / 2;
    }
};

// Approach 3 Brute force. 
class Solution {
  public:
    void solve(int node, vector<vector<int>>&adj, vector<int>&visited, int &cnt, int parent){
        
        visited[node]=1;
        
        for(auto nbr:adj[node]){
            
            if(!visited[nbr] ){
                
                cnt++;
                solve(nbr,adj,visited,cnt,node);
            }
            else{
                if(nbr != parent) cnt++;
            }
        }
    }
  
    int countEdges(vector<vector<int>> &adj) {
        // code here
        
        int cnt = 0, n = adj.size();
        vector<int>visited(n,0);
        
        for(int i=0; i<n; i++){
            
            if(!visited[i]){
                solve(i,adj,visited,cnt,-1);
            }
        }
        
        return cnt;
    }
