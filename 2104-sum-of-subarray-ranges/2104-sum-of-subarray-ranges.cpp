
class Solution {
public:

    long long sumMax(vector<int>& nums) {
        int n = nums.size();
        stack<int> st;
        long long ans = 0;

        for(int i = 0; i <= n; i++) {

            while(!st.empty() &&
                  (i == n || nums[st.top()] < nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                long long count =
                    (long long)(mid - left) * (right - mid);

                ans += count * nums[mid];
            }

            st.push(i);
        }

        return ans;
    }

    long long sumMin(vector<int>& nums) {
        int n = nums.size();
        stack<int> st;
        long long ans = 0;

        for(int i = 0; i <= n; i++) {

            while(!st.empty() &&
                  (i == n || nums[st.top()] > nums[i])) {

                int mid = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                long long count =
                    (long long)(mid - left) * (right - mid);

                ans += count * nums[mid];
            }

            st.push(i);
        }

        return ans;
    }

    long long subArrayRanges(vector<int>& nums) {

        return sumMax(nums) - sumMin(nums);
    }
};
