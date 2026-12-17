class Solution {
public:
    int longestArithmetic(vector<int>& a) {
        int n = a.size();
        vector<int> L(n, 1), R(n, 1);
        L[1] = 2;
        R[n-2] = 2;

        for (int i = 2; i < n; i++)
            L[i] = (a[i] - a[i-1] == a[i-1] - a[i-2]) ? L[i-1] + 1 : 2;

        for (int i = n-3; i >= 0; i--)
            R[i] = (a[i+1] - a[i] == a[i+2] - a[i+1]) ? R[i+1] + 1 : 2;

        int ans = 0;
        for (int i = 0; i < n; i++) {
            if (i > 0) ans = max(ans, L[i-1] + 1);
            if (i < n-1) ans = max(ans, R[i+1] + 1);

            if (i == 0 || i == n-1) continue;

            int gap = a[i+1] - a[i-1];
            if (gap % 2 != 0) continue;
            int d = gap / 2;

            int left = 1, right = 1;
            if (i >= 2 && a[i-1] - a[i-2] == d) left = L[i-1];
            if (i+2 < n && a[i+2] - a[i+1] == d) right = R[i+1];

            ans = max(ans, left + 1 + right);
        }
        return ans;
    }
};