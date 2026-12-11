// Approach 1: Optimized BFS for every vertex
// Intuition: Perform BFS from every vertex while maintaining the distance and parent of each node. If 
// an already visited neighbor is encountered that is not the parent of the current node, a cycle exists. 
// Maintain the minimum cycle-length candidate across all BFS traversals.
// - Time Complexity: \(O(V(V+E))\)
// - Auxiliary Space Complexity: \(O(V)\)
// - Worst-case TC for a dense graph: \(O(V^3)\)
class Solution {
public:

    int shortCycle(vector<vector<int>>& adj) {

        // Store the minimum cycle length found so far.
        int minEdges = 1e8;

        // Perform BFS from every vertex.
        for (int startNode = 0; startNode < adj.size(); startNode++) {

            // Store the shortest distance from startNode to each vertex.
            vector<int> distance(adj.size(), 0);

            // Track visited vertices for the current BFS.
            vector<int> visited(adj.size(), 0);

            // {Current node, Parent node}
            queue<vector<int>> q; 

            // Start BFS with no parent for the starting vertex.
            q.push({startNode, -1});
            visited[startNode] = 1;

            while (!q.empty()) {

                int node = q.front()[0];
                int parent = q.front()[1];

                q.pop();

                for (auto nbr : adj[node]) {

                    // An already visited neighbor that is not
                    // the parent indicates the existence of a cycle.
                    if (visited[nbr] and nbr != parent) {

                        // Calculate the cycle-length candidate:
                        // Distance from startNode to current node
                        // + Distance from startNode to neighbor
                        // + 1 for the connecting edge.
                        //
                        // This may overestimate the actual cycle length
                        // if both paths share a common ancestor.
                        // BFS from every vertex guarantees that the
                        // global minimum equals the shortest cycle.
                        int currEdgeCnt = 1 + distance[node] 
                                           + distance[nbr];

                        // Update the global minimum cycle length.
                        minEdges = min(minEdges, currEdgeCnt);
                    }

                    // If the neighbor is not visited, continue BFS.
                    if (!visited[nbr]) {

                        // Store the neighbor along with its parent.
                        q.push({nbr, node});

                        // Update the shortest distance from startNode.
                        distance[nbr] = distance[node] + 1;

                        // Mark the neighbor as visited.
                        visited[nbr] = 1;
                    }
                }
            }
        }

        // If no cycle was found, return -1.
        if (minEdges >= 1e8) return -1;

        return minEdges;
    }
};



// Approach 2: BFS for every edge
// Intuition: Remove each edge temporarily and find the shortest alternative path between its endpoints using 
// BFS. If such a path exists, adding the removed edge completes a cycle.
class Solution {
public:

    // Find the shortest path from src to dest,
    // without using the direct edge between them.
    int getMinEdges(int src, int dest, vector<vector<int>>& adj) {

        vector<int> visited(adj.size(), 0);

        // {Number of edges required to reach current node, current node}
        queue<pair<int, int>> q;

        q.push({0, src});
        visited[src] = 1;

        while (!q.empty()) {

            int edgeCnt = q.front().first;
            int node = q.front().second;

            q.pop();

            // BFS guarantees the shortest path to the destination.
            if (node == dest) return edgeCnt;

            for (auto nbr : adj[node]) {

                // Ignore the selected edge in both directions,
                // since the graph is undirected.
                if ((node == src and nbr == dest) or
                    (node == dest and nbr == src))
                    continue;

                // Visit unvisited neighboring vertices.
                if (!visited[nbr]) {
                    q.push({edgeCnt + 1, nbr});
                    visited[nbr] = 1;
                }
            }
        }

        // No alternative path exists between src and dest.
        return 1e8;
    }

    int shortCycle(vector<vector<int>>& adj) {

        int minEdges = 1e8;

        // Consider every unique edge in the graph.
        for (int node = 0; node < adj.size(); node++) {

            for (auto nbr : adj[node]) {

                // Avoid processing the same undirected edge twice.
                if (node > nbr) continue;

                int dest = nbr;
                int src = node;

                // Find the shortest alternative path and add 1
                // to include the removed edge and complete the cycle.
                minEdges = min(minEdges, 
                               getMinEdges(src, dest, adj) + 1);
            }
        }

        // If no cycle was found, return -1.
        if (minEdges >= 1e8) return -1;

        return minEdges;
    }
};