class Solution:
    def secondHighest(self, s: str) -> int:
        ans=[]
        prev=0
        for each in s:
            if(each.isdigit()):
                if(int(each) not in ans):
                     ans.append(int(each))

        ans.sort(reverse=True)
        if(len(ans)<2):
            return -1
        return ans[1]
        