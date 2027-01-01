from math import log2


class Solution:
    def countLocalMaximums(self, matrix: list[list[int]]) -> int:
        n, m = len(matrix), len(matrix[0])

        k, l = int(log2(n)) + 1, int(log2(m)) + 1
        dp = [[[[0] * l for _ in range(k)] for _ in range(m)] for _ in range(n)]

        for r in range(n):
            for c in range(m):
                dp[r][c][0][0] = matrix[r][c]
        
        for i in range(k):
            for j in range(l):
                if i == 0 and j == 0: continue
                for r in range(n-(1<<i)+1):
                    for c in range(m-(1<<j)+1):
                        if i: dp[r][c][i][j] = max(dp[r][c][i-1][j], dp[r+(1<<(i-1))][c][i-1][j])
                        if j: dp[r][c][i][j] = max(dp[r][c][i][j-1], dp[r][c+(1<<(j-1))][i][j-1])
        
        def maxVal(x1: int, y1:int, x2:int, y2: int) -> int:
            p, q = int(log2(x2 - x1 + 1)), int(log2(y2 - y1 + 1))
            m1 = dp[x1][y1][p][q]
            m2 = dp[x1][y2 - (1 << q) + 1][p][q]
            m3 = dp[x2 - (1 << p) + 1][y1][p][q]
            m4 = dp[x2 - (1 << p) + 1][y2 - (1 << q) + 1][p][q]
            return max(m1, m2, m3, m4)

        ans = 0
        for r in range(n):
            for c in range(m):
                if matrix[r][c] == 0: continue
                x = matrix[r][c]
                r1, c1 = max(0, r-x), max(0, c-x+1)
                r2, c2 = min(n-1, r+x), min(m-1, c+x-1)
                if x < maxVal(r1, c1, r2, c2): continue
                r1, c1 = max(0, r-x+1), max(0, c-x)
                r2, c2 = min(n-1, r+x-1), min(m-1, c+x);                        
                if x >= maxVal(r1, c1, r2, c2): ans += 1
        return ans

