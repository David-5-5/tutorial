from typing import List


class Solution:
    def numberOfRoutes(self, grid: List[str], d: int) -> int:
        # DP + 前缀和优化
        mod = 10 **9 + 7
        m, n = len(grid), len(grid[0])

        pres0, dp0 = [[0] * (n + 1) for _ in range(2)], [[0] * n for _ in range(2)]
        for i, v in enumerate(grid[0]):
            if v == '.': dp0[0][i] = 1
            pres0[0][i+1] = pres0[0][i] + dp0[0][i]
        
        for i, v in enumerate(grid[0]):
            if v == '.':
                l, r = max(0, i - d), min(n-1, i + d)
                dp0[1][i] = pres0[0][r+1] - pres0[0][l]
            pres0[1][i+1] = pres0[1][i] + dp0[1][i]
        
        for j in range(1, m):
            pres1, dp1 = [[0] * (n + 1) for _ in range(2)], [[0] * n for _ in range(2)]
            for i, v in enumerate(grid[j]):
                if v == '.':
                    l, r = max(0, i-d+1), min(n-1, i+d-1)
                    dp1[0][i] = pres0[1][r+1] - pres0[1][l]
                pres1[0][i+1] = pres1[0][i] + dp1[0][i]
            
            for i, v in enumerate(grid[j]):
                if v == '.':
                    l, r = max(0, i - d), min(n-1, i + d)
                    dp1[1][i] = pres1[0][r+1] - pres1[0][l]
                pres1[1][i+1] = pres1[1][i] + dp1[1][i]

            pres0, dp0 = pres1, dp1

        return sum(dp0[1]) % mod

    def numberOfRoutes2(self, grid: List[str], d: int) -> int:
        # 自行解答 DP + 前缀和优化 代码优化
        mod = 10 **9 + 7
        m, n = len(grid), len(grid[0])

        pres, dp = [[0] * (n + 1) for _ in range(2)], [0] * n
        
        for j in range(m):
            cur, prev = 0, 1
            for i, v in enumerate(grid[j]):
                if v == '.':
                    if j == 0: dp[i] = 1
                    else:
                        l, r = max(0, i-d+1), min(n-1, i+d-1)
                        dp[i] = pres[prev][r+1] - pres[prev][l]
                else: dp[i] = 0
                pres[cur][i+1] = pres[cur][i] + dp[i]

            cur, prev = prev, cur
            for i, v in enumerate(grid[j]):
                if v == '.':
                    l, r = max(0, i - d), min(n-1, i + d)
                    dp[i] = pres[prev][r+1] - pres[prev][l]
                pres[cur][i+1] = pres[cur][i] + dp[i]

        return sum(dp) % mod