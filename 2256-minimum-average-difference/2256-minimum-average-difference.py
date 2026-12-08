class Solution:
    def minimumAverageDifference(self, nums: list[int]) -> int:
        n=len(nums)
        ans=0
        Summing=0
        totalSum=sum(nums)
        minDiff=totalSum

        for i in range(n):
            Summing+=nums[i]
            remainingTotal=totalSum-Summing
            absDiff=None
            if(i==n-1):
                absDiff=(Summing/n)
            else:
                absDiff=abs((Summing//(i+1))-(remainingTotal//(n-i-1)))
            
            if(absDiff<minDiff):
                minDiff=absDiff
                ans=i
            
        return ans
        
        