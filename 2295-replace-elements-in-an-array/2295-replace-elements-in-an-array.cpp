class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n=nums.size();
        unordered_map<int,int> mp;
        for(int i=0;i<n;i++){
            mp[nums[i]]=i;
        }
        for (const auto& each:operations){
           if(mp.find(each[0])!=mp.end()){
                int i = mp[each[0]];
                mp.erase(each[0]);      
                nums[i] = each[1];
                mp[each[1]] = i; 
           }
        }
        return nums;

        
        
    }
};