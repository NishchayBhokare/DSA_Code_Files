//Leetcode: 3732. Maximum Product of Three Elements After One Replacement

//Approach 1: Optimised solution TC-O(N) SC-O(N)
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n=nums.size();
        vector<int>temp;
        for(auto num:nums) temp.push_back(abs(num));

        int num1=INT_MIN,num2=INT_MIN;

        for(auto val:temp){
            if(val>num1){
                num2=num1;
                num1=val;
            }
            else if(val>num2) num2=val;
        }

        return 1LL*1e5*num1*num2;
    }
};


//Approach 2: Sorting approach TC-O(Nlogn) SC-O(N)
class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n=nums.size();
        vector<int>temp;
        for(auto num:nums) temp.push_back(abs(num));

        sort(temp.begin(),temp.end());

        return 1LL*1e5*temp[n-2]*temp[n-1];
    }
};