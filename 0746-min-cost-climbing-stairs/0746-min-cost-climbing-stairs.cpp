class Solution {
public:
    int fun(int i,vector<int> &cost){
        int n=cost.size();
        if(i>=n){
            return 0;
        }

        return cost[i]+min(fun(i+1,cost),fun(i+2,cost));

    }

    int minCostClimbingStairs(vector<int>& cost) {
        int n=cost.size();
        cost.push_back(0);
        vector<int> dp(n+1,-1);
        dp[0]=cost[0];
        dp[1]=cost[1];

        for(int i=2;i<=n;i++){
            dp[i]=cost[i]+min(dp[i-1],dp[i-2]);
        }
        return dp[n];

        
    }
};