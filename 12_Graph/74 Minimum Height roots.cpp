//Approach 1: Optimised approach by eliminating height or maxHeihgt. TC-O(V+E) SC-O(V)
class Solution {
public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {

        int n = adj.size();

        // Handle a tree containing only one vertex.
        if(n == 1) return {0};

        vector<int> deg(n, 0);
        queue<int> q;

        // Calculate degrees and push all initial leaf nodes.
        for(int node = 0; node < n; node++){

            deg[node] = adj[node].size();

            if(deg[node] == 1){
                q.push(node);
            }
        }

        vector<int> ans;

        while(!q.empty()){

            // Number of nodes belonging to the current layer.
            int size = q.size();

            // Discard nodes belonging to the previous layer.
            ans.clear();

            // Process all nodes of the current layer.
            while(size--){

                int node = q.front();
                q.pop();

                ans.push_back(node);

                for(auto nbr : adj[node]){

                    // Remove the connection with the current leaf.
                    deg[nbr]--;

                    // Push newly formed leaf nodes for the next layer.
                    if(deg[nbr] == 1){
                        q.push(nbr);
                    }
                }
            }
        }

        // The final layer contains the minimum-height roots.
        return ans;
    }
};



// Approach 2: Optimised but using height and maxHeihgt, approach TC-O(V+E) SC-O(V)
class Solution { 
public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {

        int n = adj.size();

        // If the tree contains only one vertex,
        // that vertex itself is the minimum-height root.
        if(adj.size() == 1) return {0};

        // Store the degree of each vertex.
        vector<int> deg(n, 0);

        // {Current node, Leaf removal layer}
        queue<pair<int, int>> q;

        // Calculate the degree of every vertex
        // and push all initial leaf nodes into the queue.
        for(int node = 0; node < n; node++){

            deg[node] = adj[node].size();

            // A vertex with degree 1 is a leaf node.
            if(deg[node] == 1) q.push({node, 1});
        }

        // Store the minimum-height root candidates.
        vector<int> ans;

        // Track the maximum leaf removal layer reached.
        int maxHeight = 0;

        while(!q.empty()){

            int node = q.front().first;
            int height = q.front().second;

            q.pop();

            // If a new deeper layer is reached,
            // discard the nodes from the previous layer.
            if(height > maxHeight){

                ans.clear();
                ans.push_back(node);
                maxHeight = height;
            }

            // If the node belongs to the same deepest layer,
            // include it as another potential minimum-height root.
            else if(height == maxHeight) ans.push_back(node);

            for(auto nbr : adj[node]){

                // Removing the current leaf node reduces
                // the degree of its neighboring vertices.
                deg[nbr]--;

                // If the neighbor's degree becomes 1,
                // it becomes a leaf of the remaining tree.
                //
                // Push it into the queue for the next layer.
                if(deg[nbr] == 1){
                    q.push({nbr, height + 1});
                }
            }
        }

        // The nodes in the final removal layer are the
        // centers of the tree and the minimum-height roots.
        return ans;
    }
};


//Approach 3:The diameter represents the longest path between any two vertices in a tree. 
// To minimize the tree height, we need to balance the distance from the root to both endpoints of 
// the diameter. Therefore, the middle node(s) of the diameter path are the minimum-height roots. We 
// use two BFS traversals to find the diameter endpoints and a parent array to reconstruct the actual 
// diameter path. If the path contains an odd number of vertices, there is one middle node; otherwise,
//  there are two middle nodes
//TC-O(V+E) SC-O(V)

 
class Solution {
public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {

        // 1. Find the farthest node from any arbitrary node.
        int n = adj.size();
        vector<int> visited(n, 0);
        queue<pair<int, int>> q;

        q.push({0, 1});
        visited[0] = 1;

        int maxLen = 0, startNode = 0;

        while(!q.empty()){

            auto nodeData = q.front();
            q.pop();

            int node = nodeData.first;
            int len = nodeData.second;

            if(len > maxLen){
                maxLen = len;
                startNode = node;
            }

            for(auto nbr : adj[node]){

                if(!visited[nbr]){
                    q.push({nbr, len + 1});
                    visited[nbr] = 1;
                }
            }
        }

        // 2. Find the other endpoint of the diameter.
        fill(visited.begin(), visited.end(), 0);

        // Store the parent of each node to reconstruct the path.
        vector<int> parent(n, -1);

        q.push({startNode, 1});
        visited[startNode] = 1;

        maxLen = 0;
        int endNode = startNode;

        while(!q.empty()){

            int node = q.front().first;
            int len = q.front().second;

            q.pop();

            if(len > maxLen){
                maxLen = len;
                endNode = node;
            }

            for(auto nbr : adj[node]){

                if(!visited[nbr]){

                    // Store the parent of the neighboring node.
                    parent[nbr] = node;

                    q.push({nbr, len + 1});
                    visited[nbr] = 1;
                }
            }
        }

        // 3. Reconstruct the actual diameter path.
        vector<int> path;

        int currNode = endNode;

        while(currNode != -1){
            path.push_back(currNode);
            currNode = parent[currNode];
        }

        // 4. Return the middle node(s) of the diameter path.
        int size = path.size();

        vector<int> ans;

        if(size % 2 == 0){
            ans.push_back(path[size / 2 - 1]);
        }

        ans.push_back(path[size / 2]);

        return ans;
    }
};