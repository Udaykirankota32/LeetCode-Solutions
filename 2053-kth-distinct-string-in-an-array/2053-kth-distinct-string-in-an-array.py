class Solution:
    def kthDistinct(self, arr: list[str], k: int) -> str:
        freq={}
        ans=[]

        for each in arr:
            freq[each]=freq.get(each,0)+1
        
        for key, value in freq.items():
            if(value==1):
                ans.append(key)
        
        if(len(ans)<k):
            return ""
        return ans[k-1]


        
        