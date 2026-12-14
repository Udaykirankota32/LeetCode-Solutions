class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        vector<int> pos;
        
        for (int each :nums){
           pos.push_back(abs(each));
        }
        sort(pos.begin(),pos.end(),[](int a, int b){
            return a>b;
        });
        
        long long prd=1LL *(pos[0])*(pos[1])*(1e5);
        
        return prd;
    }
};