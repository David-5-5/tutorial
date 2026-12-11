from functools import cache


class Solution:
    def possiblyEquals(self, s1: str, s2: str) -> bool:
        # 自行解答 2804
        # 记忆化搜索 + 分类讨论
        m, n = len(s1), len(s2)

        @cache
        def dfs(i: int, j: int, d:int) -> bool:
            if i == m and j == n:
                return d == 0
            
            if i < m and '1' <= s1[i] <= '9':
                i1, cnt = i, 0 
                while i1 < m and '1' <= s1[i1] <= '9':
                    cnt = cnt * 10 + ord(s1[i1]) - ord('0')
                    if dfs(i1+1, j, d + cnt): return True
                    i1 += 1
            elif j < n and '1' <= s2[j] <= '9':
                j1, cnt = j, 0 
                while j1 < n and '1' <= s2[j1] <= '9':
                    cnt = cnt * 10 + ord(s2[j1]) - ord('0')
                    if dfs(i, j1+1, d - cnt): return True
                    j1 += 1
            elif i == m:
                return dfs(i, j+1, d-1)
            elif j == n:
                return dfs(i+1, j, d+1)
            else:
                if d == 0:
                    if s1[i] != s2[j]: return False
                    else: return dfs(i+1, j+1, d)
                elif d > 0:
                    return dfs(i, j+1, d-1)
                else: return dfs(i+1, j, d+1)
                    
            return False
        
        return dfs(0, 0, 0)

if __name__ == "__main__":
    print(Solution().possiblyEquals("l123e", "44"))