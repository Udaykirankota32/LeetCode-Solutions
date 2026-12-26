class Solution:
    def maxSubArray(self, nums: list[int]) -> int:
        n=len(nums)
        
        ans=-1e9
        sum=0
        for i in range(n):
            sum+=nums[i]
            ans=max(sum,ans)
            if(sum<0 ):
                sum=0
                
        return ans
            