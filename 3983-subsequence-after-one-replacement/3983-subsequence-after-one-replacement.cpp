class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();
        if (n > m) return false;

        vector<int> pre(n + 1), suf(n + 1);

        pre[0] = 0;
        for (int i = 0; i < n; i++) {
            if (pre[i] > m) { pre[i + 1] = m + 1; continue; }   // prefix already failed
            int j = pre[i];
            while (j < m && t[j] != s[i]) j++;                  // earliest match
            pre[i + 1] = (j < m) ? j + 1 : m + 1;
        }

        suf[n] = m;
        for (int i = n - 1; i >= 0; i--) {
            if (suf[i + 1] < 0) { suf[i] = -1; continue; }      // suffix already failed
            int j = suf[i + 1] - 1;
            while (j >= 0 && t[j] != s[i]) j--;                 // latest match
            suf[i] = j;                                          // -1 if not found
        }

        for (int k = 0; k < n; k++)                              // try s[k] as wildcard
            if (pre[k] <= m && suf[k + 1] >= 0 && pre[k] < suf[k + 1])
                return true;

        return false;
    }
};