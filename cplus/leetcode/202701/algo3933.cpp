#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countLocalMaximums(vector<vector<int>>& matrix) {
        // 参考题解 二维 SP 表
        int n = matrix.size(), m = matrix[0].size();
        int k = log2(n) + 1, l = log2(m) + 1;
        
        // Intitial SP (max)
        // int dp[m][n][k][l];
        vector dp(n, vector(m, vector(k, vector<int>(l))));
        for (int r=0; r<n; r++) for (int c=0; c<m; c++) {
            dp[r][c][0][0] = matrix[r][c];
        }

        for (int i=0; i<k; i++) for (int j=0; j<l; j++) {
            if (i == 0 && j == 0) continue;
            for (int r=0; r+(1<<i)<=n; r++) for (int c=0; c+(1<<j)<=m; c++) {
                if (i) dp[r][c][i][j] = max(dp[r][c][i-1][j], dp[r+(1<<(i-1))][c][i-1][j]);
                if (j) dp[r][c][i][j] = max(dp[r][c][i][j-1], dp[r][c+(1<<(j-1))][i][j-1]);
            }            
        }

        auto maxVal = [&] (int x1, int y1, int x2, int y2) -> int {
            int p = log2(x2 - x1 + 1), q = log2(y2 - y1 + 1);
            int m1 = dp[x1][y1][p][q];
            int m2 = dp[x1][y2 - (1 << q) + 1][p][q];
            int m3 = dp[x2 - (1 << p) + 1][y1][p][q];
            int m4 = dp[x2 - (1 << p) + 1][y2 - (1 << q) + 1][p][q];
            return max({m1, m2, m3, m4});
        };

        int ans = 0;
        for (int r=0; r<n; r++) for (int c=0; c<m; c++) {
            if (matrix[r][c] == 0) continue;
            auto & x = matrix[r][c];
            auto r1 = max(0, r-x), c1 = max(0, c-x+1);
            auto r2 = min(n-1, r+x), c2 = min(m-1, c+x-1);
            if (x<maxVal(r1, c1, r2, c2)) continue;
            r1 = max(0, r-x+1), c1 = max(0, c-x);
            r2 = min(n-1, r+x-1), c2 = min(m-1, c+x);
            if (x>=maxVal(r1, c1, r2, c2)) ans ++;
        }

        return ans;
    }
};