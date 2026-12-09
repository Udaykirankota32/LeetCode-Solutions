class Solution:
    def matchReplacement(self, s: str, sub: str, mappings: list[list[str]]) -> bool:
        ok=set()
        for old,new in mappings:
            ok.add((old,new))
        
        n,k=len(s),len(sub)

        for i in range(n-k+1):
            for j in range(k):
                a=sub[j]
                b=s[i+j]

                if(a!=b and (a,b) not in ok):
                    break
            else : 
                return True
        
        return False
        
        