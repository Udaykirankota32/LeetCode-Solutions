class Solution:
    def minDeletion(self, s: str, k: int) -> int:
        n=len(s)
        if(k>n):
            return 0
        st=set(s)
        m=len(st)
        if(k>m):
            return 0
        freq={}
        for each in s:
            freq[each]=freq.get(each,0)+1
        freqlist=list(freq.values())
        
        freqlist.sort()
        ans= m-k
        return sum(freqlist[0:ans])
        

        