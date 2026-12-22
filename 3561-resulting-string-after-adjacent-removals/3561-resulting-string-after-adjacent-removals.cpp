class Solution {
public:
    string resultingString(string s) {
        stack<char> st;
        for(char each:s){
            if(st.empty()){
                st.push(each);
            }
            else{
             auto top=st.top();
             int topV=top-'a';
             int eachV=each-'a';
             if(abs(topV-eachV)==1 || abs(topV-eachV)==25){
                st.pop();
             }
             else{
                st.push(each);
             }
            }

        }
        string ans="";
        while(!st.empty()){
            ans+=st.top();
            st.pop();
        }
         reverse(ans.begin(),ans.end());
         return ans;
        
    }
};