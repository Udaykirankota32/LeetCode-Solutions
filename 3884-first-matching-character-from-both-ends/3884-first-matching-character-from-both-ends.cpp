class Solution {
public:
    int firstMatchingIndex(string s) {
        int n=s.size();
        int left=0;
        int right=n-1;

        while(left<=right && s[left]!=s[right]){
            left++;
            right--;
        }
        if(left>right) return -1;
        return left;
        
    }
};