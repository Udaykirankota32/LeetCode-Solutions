class Solution:
    def maxAmount(self,i:int,nums:list[int],dp:list[int])-> int:
        if(i==0):
             dp[0]=nums[0]
             return dp[0]
            
        if(i==1):
            dp[i]=max(nums[0],nums[1])
            return dp[i]

        if(dp[i]!=-1):
            return dp[i]
            
        
        opt1=nums[i]+self.maxAmount(i-2,nums,dp)
        opt2=self.maxAmount(i-1,nums,dp)
        dp[i]=max(opt1,opt2)
        return dp[i]

    def rob(self, nums: list[int]) -> int:
        
        n=len(nums)
        dp = [-1] * (n)
        return self.maxAmount(n-1,nums,dp)
        
        
        