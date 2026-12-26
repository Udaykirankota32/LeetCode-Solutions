class Solution {
public:
    vector<int> toggleLightBulbs(vector<int>& bulbs) {
        unordered_map<int,int> freq;
        vector<int> ans;
        for (int each:bulbs){
            freq[each]+=1;
        }
        for(const auto &each: freq){
            if((each.second)%2!=0){
                ans.push_back(each.first);
            }
        }
        sort(ans.begin(),ans.end());
        return ans;


        
    }
};