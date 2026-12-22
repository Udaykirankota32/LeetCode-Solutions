class Solution:
    def findMaxConsecutiveOnes(self, nums: list[int]) -> int:
        ans=0
        n=len(nums)
        count=0
        for each in nums:
            if(each==0):
                ans=max(ans,count)
                count=0
            else:
                count+=1
        ans=max(ans,count)

        
        return ans
        