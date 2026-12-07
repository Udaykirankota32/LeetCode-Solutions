class Solution:
    def maxProfit(self, prices: list[int]) -> int:
        ans=0
        n=len(prices)
        minV=prices[0]
        for i in range(n):
           cur=prices[i]
           minV=min(minV,prices[i])
           ans=max(ans,cur-minV)
        
        return ans