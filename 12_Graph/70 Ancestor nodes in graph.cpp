//GFG.

//Approach 1: Optimised approach TC-O(V*(E+Vlogv)) SC-O(V2)
//1. calculate indegree for every node and put nodes who has indeg as 0.
//2. loop over queue, for every nbr of current node in queue, add all ancerstors of node and current node
// itself in the ancestor list of nbr node and decrement indeg of nbr. 
//3. If indeg of nbr becomes zero then add nbr node into queue and perform same process.
class Solution {
public:
    vector<vector<int>> getAncestors(int V, vector<vector<int>>& adj) {

        vector<int> indegree(V, 0);

        // Calculate indegree
        for (int u = 0; u < V; u++) {
            for (int v : adj[u]) {
                indegree[v]++;
            }
        }

        vector<set<int>> ancestors(V);

        queue<int> q;

        for (int i = 0; i < V; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            for (int nbr : adj[node]) {

                // Current node is an ancestor of nbr
                ancestors[nbr].insert(node);

                // All ancestors of current node are also
                // ancestors of its neighbor
                for (int ancestor : ancestors[node]) {
                    ancestors[nbr].insert(ancestor);
                }

                indegree[nbr]--;

                if (indegree[nbr] == 0) {
                    q.push(nbr);
                }
            }
        }

        vector<vector<int>> ans(V);

        for (int i = 0; i < V; i++) {
            ans[i] = vector<int>(
                ancestors[i].begin(),
                ancestors[i].end()
            );
        }

        return ans;
    }
};

//Approach 2: Find ancesort for every node. TC-O(v*(V+E)) SC-O(V2)
#include <iostream>
#include <vector>
using namespace std;

// DFS to explore all reachable nodes from 'u'
void dfs(int u, vector<vector<int>> &adj, vector<bool> &vis)
{
    // mark current node as visited
    vis[u] = true;
    for (int v : adj[u])
    {
        if (!vis[v])

            // visit all neighbors
            dfs(v, adj, vis);
    }
}

// Find ancestors of each node
vector<vector<int>> findAncestors(vector<vector<int>> &adj)
{
    int n = adj.size();

    // Create reversed adjacency list
    vector<vector<int>> adjRev(n);
    for (int u = 0; u < n; u++)
    {
        for (int v : adj[u])
        {
            // reverse the edge: v -> u
            adjRev[v].push_back(u);
        }
    }

    // store ancestors of each node
    vector<vector<int>> res(n);

    for (int i = 0; i < n; i++)
    {
        // visited array for DFS
        vector<bool> vis(n, false);

        // DFS from node i in reversed graph
        dfs(i, adjRev, vis);

        // Collect all visited nodes except the node itself as ancestors
        for (int j = 0; j < n; j++)
        {
            if (vis[j] && i != j)
                res[i].push_back(j);
        }
    }

    return res;
}