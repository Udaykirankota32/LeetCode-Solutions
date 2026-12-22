class Solution:
    def resultingString(self, s: str) -> str:
        n=len(s)
        st=[]
        for each in s:
            if(len(st)==0):
                st.append(each)
            else:
                top=st[-1]
                if(abs(ord(top)-ord(each))==1 or abs(ord(top)-ord(each))==25 ):
                    st.pop()
                else:
                    st.append(each)
        
        ans=""
        for i in (st):
            ans+=i
        return ans




        