class Solution:
    def maxProfit(self, prices: list[int]) -> int:
        ans=0
        n=len(prices)
        minV=1e4
        maxV=0
        for i in range(n):
           cur=prices[i]

           if(cur<=minV):
            minV=cur
            maxV=cur
           
           else:
            maxV=max(maxV,cur)
           
           ans=max(ans,maxV-minV)
            

            
        
        return ans