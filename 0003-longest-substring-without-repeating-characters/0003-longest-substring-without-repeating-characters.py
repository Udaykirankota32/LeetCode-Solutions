class Solution:
    def lengthOfLongestSubstring(self, s: str) -> int:
        n=len(s)
        freq={}
        ans=0
        l=0
        for i in range(n):
            if(s[i] in freq and l<=freq[s[i]]):
                l=freq[s[i]]+1
            freq[s[i]]=i

            ans=max(ans,i-l+1)
        return ans
       