class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        freq[0] = 1;                       // empty prefix
        int sum = 0, ans = 0;

        for (int x : nums) {
            sum += x;
            auto it = freq.find(sum - k);  // earlier starting points
            if (it != freq.end()) ans += it->second;
            freq[sum]++;                   // store after checking
        }
        return ans;
    }
};