class Solution:
    def productExceptSelf(self, nums: list[int]) -> list[int]:
        n=len(nums)
        ans=[1]*n
        left=1
        for i in range(n):
            ans[i]=left
            left*=nums[i]
        
        right=1
        for i in range(n):
            ans[n-i-1]*=right
            right*=nums[n-i-1]
        return ans

        
