class Solution {
public:
    int findingSubArr(int i,vector<int> &dp,vector<int> &nums){
        if(i==0){
         
          dp[0]=nums[0];
          return dp[0];
        }

        if(dp[i]!=INT_MIN) return dp[i];

        dp[i]=max(nums[i],nums[i]+findingSubArr(i-1,dp,nums));
        return dp[i];

    }

    int maxSubArray(vector<int>& nums) {
        int n=nums.size();
        vector<int> dp(n,INT_MIN);
        int ans=INT_MIN;
        
        for(int i=0;i<n;i++){
            findingSubArr(i,dp,nums);
           ans= max(dp[i],ans);
        }
        return ans;

        
    }
};