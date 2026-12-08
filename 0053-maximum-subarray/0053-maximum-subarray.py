class Solution:
    def maxSubArray(self, nums: list[int]) -> int:
        n=len(nums)
        dp=[-1e4]*n
        dp[0]=nums[0]
        ans=dp[0]

        for i in range(1,n):
            dp[i]=max(nums[i],nums[i]+dp[i-1])
            ans=max(ans,dp[i])
        
        return ans

        
        