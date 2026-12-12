//Leetcode.
// Important observation for future revision: Whenever an operation globally replaces one value with 
// another and creates transitive relationships between values, consider using DSU to maintain groups 
// of equivalent values. Count only successful unions to determine the minimum number of merge 
// operations.

class DisjointSet {
public:
    vector<int> parent;
    vector<int> size;

    // Initialize every node as an independent component.
    DisjointSet(int n){

        size.resize(n, 1);
        parent.resize(n);

        for(int i = 0; i < n; i++) 
            parent[i] = i;
    }

    // Find the ultimate parent using path compression.
    int findParent(int up){

        if(parent[up] == up) return up;

        return parent[up] = findParent(parent[up]);
    }

    // Merge two components using union by size.
    int makeUnion(int u, int v){

        int up = findParent(u);
        int vp = findParent(v);

        // Merge only if both nodes belong to different components.
        if(up != vp){

            // Attach the smaller component to the larger component.
            if(size[up] >= size[vp]){

                size[up] += size[vp];
                parent[vp] = up;
            }
            else{

                size[vp] += size[up];
                parent[up] = vp;
            }

            // A successful union requires one replacement operation.
            return 1;
        }

        // Both values are already equivalent.
        // No additional replacement operation is required.
        return 0;
    }
};

class Solution {
public:
    int minOperations(vector<int>& nums) {

        unordered_map<int, int> mp;
        int id = 0;

        // Coordinate compression:
        // Since values can be as large as 10^9,
        // assign a unique ID to every distinct value.
        for(auto num : nums){

            if(mp.find(num) == mp.end()){
                mp[num] = id++;
            }
        }

        // Initialize two pointers and the operation counter.
        int i = 0, j = nums.size() - 1, step = 0;

        // Initialize DSU for all distinct values.
        DisjointSet ds(id);

        // Compare symmetric elements of the array.
        while(i < j){

            // Symmetric elements must eventually become equal
            // to transform the array into a palindrome.
            //
            // Merge their components using compressed IDs.
            // Count only successful union operations.
            step += ds.makeUnion(mp[nums[i]], mp[nums[j]]);

            i++;
            j--;
        }

        // Return the minimum number of replacement operations.
        return step;
    }
};