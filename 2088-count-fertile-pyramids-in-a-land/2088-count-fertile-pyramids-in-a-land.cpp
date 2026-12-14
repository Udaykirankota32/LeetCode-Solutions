class Solution {
   
    int solve(vector<vector<int>> g) {
        int m = g.size(), n = g[0].size(), ans = 0;// here first i tried to find the size and then tried to start the loop fromt the m-2 
        for (int r = m - 2; r >= 0; r--) {
            for (int c = 1; c < n - 1; c++) {
                if (g[r][c] == 0) continue;
                g[r][c] = 1 + min({g[r+1][c-1], g[r+1][c], g[r+1][c+1]});
                ans += g[r][c] - 1;
            }
        }
        return ans;
    }
public:
    int countPyramids(vector<vector<int>>& grid) {
        int upright = solve(grid);
        reverse(grid.begin(), grid.end());
        return upright + solve(grid);
    }
};