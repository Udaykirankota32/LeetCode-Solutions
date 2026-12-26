class Solution:
    def maxSubArray(self, nums: list[int]) -> int:
        n=len(nums)
        prefix_Sum=0
        min_Prefix=0
        ans=-1e9
        for each in nums:
            prefix_Sum+=each
            ans=max(ans,prefix_Sum-min_Prefix)
            min_Prefix=min(min_Prefix,prefix_Sum)
        return ans