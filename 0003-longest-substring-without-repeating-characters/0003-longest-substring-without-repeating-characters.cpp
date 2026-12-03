class Solution {
public:
    int lengthOfLongestSubstring(string s) {
        int n=s.size();
        if(n==0 || n==1) return n;
        int left=0;
        int right=1;
        int maxL=1;
        unordered_map<char,int> hash;
        hash[s[0]]=0;
        while(right<=n-1){
            if(hash.find(s[right])!=hash.end()){
                int index=hash[s[right]];
                left=max(left,index+1);
            }
            hash[s[right]]=right;
            int stringL=right-left+1;
            maxL=max(maxL,stringL);
            right++;
        }
        

        return maxL;


        
    }
};