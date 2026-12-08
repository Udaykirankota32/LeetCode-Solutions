class Solution:
    def maxSubArray(self, nums: list[int]) -> int:
        n=len(nums)
        prevSum=nums[0]
        ans=prevSum
        curSum=None

        for i in range(1,n):
            curSum=max(nums[i],nums[i]+prevSum)
            ans=max(ans,curSum)
            prevSum=curSum
        
        return ans

        
        