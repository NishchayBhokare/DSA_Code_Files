//Approach 1: TC-O(V+E) SC-O(V+E)
// Since every vertex has at most one outgoing edge, we can use Kahn's Algorithm to eliminate all 
// vertices that are not part of a cycle. After repeatedly removing vertices with zero indegree, 
// all remaining vertices with positive indegree belong to independent cycles. Perform DFS on each unvisited remaining vertex to calculate its cycle length and maintain the maximum length among all cycles.

// Observation:
// Whenever a directed graph has at most one outgoing edge per vertex, consider using Kahn's Algorithm to eliminate all non-cycle vertices. After eliminating these vertices, every remaining vertex belongs to a cycle, allowing us to calculate cycle lengths using simple DFS or iterative traversal.

class Solution {
public:
    // DFS to calculate the length of a remaining cycle.
    void solve(int node, vector<vector<int>>& adj, 
               vector<int>& visited, int &len){

        // Mark the current vertex as visited.
        visited[node]=1;

        // Traverse the outgoing edge of the current vertex.
        for(auto nbr:adj[node]){

            // Visit only unvisited vertices to avoid infinite traversal.
            if(!visited[nbr]){

                // Include the neighboring vertex in the cycle length.
                len++;

                solve(nbr,adj,visited,len);
            }
        }
    }

    int longestCycle(vector<vector<int>>& adj) {

        // Store the indegree of every vertex.
        vector<int>indeg(adj.size(),0);

        // Calculate the indegree of all vertices.
        for(int i=0; i<adj.size(); i++){

            for(auto nbr:adj[i]){
                indeg[nbr]++;
            }
        }

        queue<int>q;

        // Insert all vertices having zero indegree into the queue.
        // These vertices cannot be part of any directed cycle.
        for(int i=0; i<indeg.size(); i++){

            if(indeg[i]==0) q.push(i);
        }

        // Apply Kahn's Algorithm to eliminate non-cycle vertices.
        while(!q.empty()){

            int node = q.front();
            q.pop();

            // Remove the outgoing edge of the current vertex.
            for(auto nbr:adj[node]){

                indeg[nbr]--;

                // If the neighboring vertex now has zero indegree,
                // it cannot be part of a cycle either.
                if(indeg[nbr]==0) q.push(nbr);
            }
        }

        // After Kahn's Algorithm, all remaining vertices with
        // positive indegree belong to cycles because each vertex
        // has at most one outgoing edge.

        // Initialize with -1 to handle graphs without any cycle.
        int maxLen = -1;

        // Maintain a visited array to avoid processing the same cycle twice.
        vector<int>visited(adj.size(),0);

        // Traverse all remaining cycle vertices.
        for(int i=0; i<indeg.size(); i++){

            // Start DFS only from an unvisited cycle vertex.
            if(indeg[i]>0 and !visited[i]){

                // Include the starting vertex in the cycle length.
                int len = 1;

                // Calculate the length of the current cycle.
                solve(i,adj,visited,len);

                // Update the maximum cycle length.
                maxLen = max(maxLen,len);
            }
        }

        // Return the longest cycle length,
        // or -1 if no cycle exists.
        return maxLen;
    }
};