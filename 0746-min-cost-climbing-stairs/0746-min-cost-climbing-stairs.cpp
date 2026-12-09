class Solution {
public:
    int fun(int i,vector<int> &cost,vector<int> &dp){
        
        if(i==0 || i==1){
            return dp[i]=0;
        }
        if(dp[i]!=-1) return dp[i];

        return dp[i]=min(fun(i-1,cost,dp)+cost[i-1],fun(i-2,cost,dp)+cost[i-2]);

    }

    int minCostClimbingStairs(vector<int>& cost) {
        int n=cost.size();
        
        vector<int> dp(n+1,-1);
        fun(n,cost,dp);
        return dp[n];

        
    }
};