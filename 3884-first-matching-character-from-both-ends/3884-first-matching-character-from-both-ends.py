class Solution:
    def firstMatchingIndex(self, s: str) -> int:
        n=len(s)
        left=0
        right=n-1
        while (left <=right and s[left]!=s[right]):
            left+=1
            right-=1
        if(left>right):
            return -1
        return left
        