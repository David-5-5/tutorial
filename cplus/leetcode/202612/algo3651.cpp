#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minCost(vector<vector<int>>& grid, int k) {
        // 参考题解，根据值域定义上一轮的后缀最小值
        int m = grid.size(), n = grid[0].size();
        int mx = 0, ans = INT_MAX;
        for (auto &row : grid) for (auto& v: row) mx = max(mx, v);

        vector<int> suf_mn_cost (mx+2, INT_MAX/2);
        for (int _=0; _<=k; _++) {
            vector<int> mn_cost (mx+1, INT_MAX/2);
            vector dp(m+1, vector<int>(n+1, INT_MAX/2));
            dp[1][1] = 0;
            for (int i=0; i<m; i++) for (int j=0; j<n; j++) {
                auto x = grid[i][j];
                dp[i+1][j+1] = min(dp[i+1][j+1], dp[i][j+1] + grid[i][j]);
                dp[i+1][j+1] = min(dp[i+1][j+1], dp[i+1][j] + grid[i][j]);
                dp[i+1][j+1] = min(dp[i+1][j+1], suf_mn_cost[x]);
                mn_cost[x] = min(mn_cost[x], dp[i+1][j+1]);
            }

            for (int x=mx; x>=0; x--) {
                suf_mn_cost[x] = min(suf_mn_cost[x+1], mn_cost[x]);
            }

            ans = min(ans, dp[m][n]);
        }

        return ans;
    }
};