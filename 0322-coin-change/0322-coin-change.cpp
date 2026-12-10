class Solution {
    int INF;
    vector<int> memo;
    int f(int rem, vector<int>& coins) {
        if (rem == 0) return 0;
        if (rem < 0) return INF;
        if (memo[rem] != -1) return memo[rem];
        int best = INF;
        for (int c : coins)
            best = min(best, 1 + f(rem - c, coins));   // 1 + INF never overflows (INF = amount+1)
        return memo[rem] = best;
    }
public:
    int coinChange(vector<int>& coins, int amount) {
        INF = amount + 1;
        memo.assign(amount + 1, -1);
        int ans = f(amount, coins);
        return ans >= INF ? -1 : ans;
    }
};