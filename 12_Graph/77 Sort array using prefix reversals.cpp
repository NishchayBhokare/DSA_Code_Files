//Approach 1: 
// Important observation for future revision
// Whenever a problem involves transforming an initial configuration into a target configuration through multiple operations, consider representing each configuration as a graph node and each operation as an edge.
// - If all operations have equal cost → BFS
// - If operations have different non-negative costs → Dijkstra
// - If the constraints are very small (N ≤ 8) → Consider exploring all possible permutations using State Space Search.
// Pattern to remember: Small constraints + State transformation + Variable operation costs → Dijkstra on an implicit graph.

// Time Complexity: O(K × N! × N × log(N!)) expected.
// Auxiliary Space Complexity: O(K × N! × N).

class Solution {
public:
    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {
        
        string str="", target="";
        for(int i=0; i<nums.size(); i++){
            str+= char(nums[i] +'0');
            target += char(i + '0');
        }
    
        priority_queue<pair<int,string>, vector<pair<int,string>>, greater<pair<int,string>> >pq;
        unordered_map<string,int>mp;

        pq.push({0,str});
        mp[str]=0;

        while(!pq.empty()){
            
            int step = pq.top().first;
            string temp = pq.top().second;
            pq.pop();

            if(step > mp[temp]) continue;

            if(temp==target) return step;

            for(int i=0; i<pre.size(); i++){
                
                reverse(temp.begin(),temp.begin()+pre[i]);

                if(mp.find(temp) == mp.end() or step+cost[i] < mp[temp]){
                    pq.push({step+cost[i], temp});
                    mp[temp]=step+cost[i];
                }

                reverse(temp.begin(),temp.begin()+pre[i]);
            }
        }

        return -1;
    }
};

//Approach 2: Drectly using vector as it is.
// Let N be the array size and K be the number of allowed prefix reversals.
// Parameter	Complexity
// Maximum possible states	N!
// Maximum transitions per state	K
// Prefix reversal	O(N)
// Vector comparison	O(N)
// Map lookup	O(N log(N!))

// For your optimized implementation:
// - Time Complexity: O(K × N! × N × log(N!))
// - Auxiliary Space Complexity: O(K × N! × N), including the priority queue.
// - Maximum distinct states: 8! = 40,320.
class Solution {
public:
    int sortArray(vector<int>& nums, vector<int>& pre, vector<int>& cost) {

        if(is_sorted(nums.begin(),nums.end())) return 0;

        priority_queue<pair<int,vector<int>>,
                       vector<pair<int,vector<int>>>,
                       greater<pair<int,vector<int>>>> pq;

        map<vector<int>,int>mp;

        pq.push({0,nums});
        mp[nums]=0;

        while(!pq.empty()){

            int step = pq.top().first;
            vector<int>temp = pq.top().second;
            pq.pop();

            // Skip outdated entries.
            if(step > mp[temp]) continue;

            if(is_sorted(temp.begin(),temp.end())) return step;

            for(int i=0; i<pre.size(); i++){

                reverse(temp.begin(),temp.begin()+pre[i]);

                if(mp.find(temp) == mp.end() or step+cost[i] < mp[temp]){
                    pq.push({step+cost[i], temp});
                    mp[temp]=step+cost[i];
                }

                reverse(temp.begin(),temp.begin()+pre[i]);
            }
        }

        return -1;
    }
};