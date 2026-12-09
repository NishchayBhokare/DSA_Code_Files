// A cycle consists of an edge and another path connecting its endpoints. Removing the edge from a cycle 
// leaves an alternative path between the same vertices.

// To find the minimum weight cycle, consider each edge (u, v, w) one at a time, temporarily ignore this 
// edge and use Dijkstra's algorithm to find the shortest path from u to v using the remaining edges. 
// If a path exists, adding w to its distance gives the weight of a cycle. Repeat this for every edge 
// and select the minimum cycle weight.

//Approach 1: Optimised Approach TC- O(E*(V+E).logV) SC-O(V+E)
class Solution {
  public:
    int solve(int src, int dest, vector<vector<vector<int>>>&adj){
        
        vector<int>dist(adj.size(),INT_MAX);
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>> >pq;
        
        dist[src]=0;
        pq.push({0,src}); //[dist,node]
        
        while(!pq.empty()){
            
            int nodeDist = pq.top().first;
            int node = pq.top().second;
            pq.pop();
            
            if(node == dest) return nodeDist;
            
            if(nodeDist > dist[node]) continue;
            
            
            for(auto nbr:adj[node]){
                
                int nbrNode = nbr[0];
                int nbrDist = nbr[1] + nodeDist;
                
                if((node==src and nbrNode==dest) || (node==dest and nbrNode==src)) continue;
                
                if(nbrDist < dist[nbrNode]){
                    
                    pq.push({nbrDist,nbrNode});
                    dist[nbrNode] = nbrDist;
                }
            }
        }
        
        return INT_MAX;
    }
  
    int findMinCycle(vector<vector<vector<int>>>& adj) {
        // code here
        
        int minAns = INT_MAX;
        
        for(int node = 0; node<adj.size(); node++){
            
            for(auto nbr:adj[node]){
                
                int nbrNode = nbr[0];
                int nbrDist = nbr[1];
                
                if(node>nbrNode) continue; //this edge is already 
                //processed as nbrNode to node.
                //if u=1 and v=3 then initially we processed 1 to 3 edge.
                //now again if u=3 and v=1 then here skip this step. 
                
                int currAns = solve(node,nbrNode,adj);
                
                if(currAns != INT_MAX) minAns = min(minAns, currAns+nbrDist);
            }
        }
        
        
        return minAns;
    }
};


//Approach 2: 