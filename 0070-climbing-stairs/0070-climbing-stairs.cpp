class Solution {
public:
    int solution(int i,vector<int> &dp){
        if(i==0 || i==1){
            return dp[i] =1;
        }
        if(dp[i]!=-1){
            return dp[i];
        }

        dp[i]=solution(i-1,dp)+solution(i-2,dp);
        return dp[i];

    }
    int climbStairs(int n) {
        vector<int> dp(n+1,-1);
         return solution (n,dp);

        
    }
};