class Solution {
public:
    int longestOnes(vector<int>& nums, int k) {
        int l = 0, zeros = 0, ans = 0;
        for (int r = 0; r < nums.size(); r++) {
            if (nums[r] == 0) zeros++;          // expand

            while (zeros > k) {                 // shrink until valid
                if (nums[l] == 0) zeros--;
                l++;
            }

            ans = max(ans, r - l + 1);          // record
        }
        return ans;
    }
};