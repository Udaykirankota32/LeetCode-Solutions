class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n=nums.size();
        unordered_map<int,int> mp;
        for(int i=0;i<n;i++){
            mp[nums[i]]=i;
        }
        for (auto each:operations){
           if(mp.find(each[0])!=mp.end()){
                auto it=mp.find(each[0]);
                nums[it->second]=each[1];
                mp[each[1]]=it->second;
           }
        }
        return nums;

        
        
    }
};