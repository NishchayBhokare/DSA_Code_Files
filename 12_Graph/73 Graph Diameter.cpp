
//Approach 1: TC-O(V+E) i.e O(V) as no. of nodes is E=V-1
// The farthest vertex from any arbitrary vertex in a tree is guaranteed to be an endpoint of some 
// diameter. Once we find that endpoint, another BFS from it gives us the longest possible path. 
class Solution {
  public:
    int solve(int startNode, vector<vector<int>>& adj, vector<int>&dist){
        
        vector<int>visited(adj.size(),0);
        queue<int>q;
    
        q.push(startNode);
        visited[startNode]=1;
        
        int farthestNode = startNode;
        
        while(!q.empty()){
            
            int node = q.front();
            q.pop();
            
            if(dist[node] > dist[farthestNode]) farthestNode = node;
            
            for(auto nbr:adj[node]){
                
                if(!visited[nbr]){
                    q.push(nbr);
                    dist[nbr] = dist[node]+1;
                    visited[nbr]=1;
                }
            }
        }
        
        return farthestNode;
    }
  
    int diameter(vector<vector<int>>& adj) {
       
        //first traverse from any node and get farthest node.
        vector<int>dist(adj.size(),0);
    
        int oneEnd = solve(0,adj,dist);
        
        fill(dist.begin(),dist.end(),0);
        
        //then start from that node and get second end. 
        int secondEnd = solve(oneEnd,adj,dist);
        
        return dist[secondEnd];
    
    }
};


//Approach 2: TC-O(V2)
// Start from every ending node. [ending node means, node whose indegree or outdegree is 1]

class Solution {
  public:
    int diameter(vector<vector<int>>& adj) {
       
      vector<int>nodeList;
       
      for(int node=0; node<adj.size(); node++){
           
          if(adj[node].size()==1){
              nodeList.push_back(node);
          }
      }
       
      int maxLen = 0;
      for(auto n:nodeList){
           
          queue<pair<int,int>>q;
          vector<int>visited(adj.size(),0);
          q.push({n,0}); //[node,length]
          visited[n]=1;
           
          while(!q.empty()){
              int node = q.front().first;
              int nodeLen = q.front().second;
               
              maxLen = max(maxLen,nodeLen);
              q.pop();
               
              for(auto nbr:adj[node]){
                   
                  if(!visited[nbr]){
                       
                      q.push({nbr,nodeLen+1});
                      visited[nbr]=1;
                  }
              }
          }
      }
       
      return maxLen;
    }
};