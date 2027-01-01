# The isBadVersion API is already defined for you.
# def isBadVersion(version: int) -> bool:

class Solution:
    def firstBadVersion(self, n: int) -> int:
        low=1
        high=n
        ans=n
        while(high>=low):
            mid=(low)+int((high-low)/2)
            if(isBadVersion(mid)):
                high=mid-1
                ans=min(mid,ans)
            else:
                low=mid+1
        return  ans
        