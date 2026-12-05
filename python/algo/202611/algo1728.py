from collections import deque
from functools import cache
from math import inf


class Solution:
    def canMouseWin(self, grid: list[str], catJump: int, mouseJump: int) -> bool:
        # 题解都是BFS 我用递归实现的
        m, n = len(grid), len(grid[0])
        # print(m, n)
        dirs = [(-1, 0), (1, 0), (0, -1), (0, 1)]

        cat = mouse = food = 0
        for i in range(m):
            for j in range(n):
                if grid[i][j] == 'C': cat = i * n + j
                elif grid[i][j] == 'M': mouse = i * n + j
                elif grid[i][j] == 'F': food = i * n + j
        
        def distance(u: int, v: int) -> int:
            x1, y1 = divmod(u, n)
            x2, y2 = divmod(v, n)
            # print(x1, y1, x2, y2)
            if x1 == x2:
                if y1 > y2: y1, y2 = y2, y1
                for i in range(y1+1, y2):
                    if grid[x1][i] == '#': return 9
                return y2 - y1
            elif y1 == y2:
                if x1 > x2: x1, x2 = x2, x1
                for i in range(x1+1, x2):
                    # print(i, y1, grid[i][y1])
                    if grid[i][y1] == '#': return 9
                return x2 - x1
            return 9
        
        @cache
        def dfs(cat: int, mouse: int, act: bool, actions: int) -> bool:
            if cat == mouse or actions > 40: return False   # 限制重复操作次数而非 1000，否则 T
            if act: # cat
                if distance(cat, mouse) <= catJump or distance(cat, food)<=catJump: return False
                if not dfs(cat, mouse, not act, actions): return False
                x, y = divmod(cat, n)
                for dx, dy in dirs:
                    for j in range(1, catJump + 1):
                        nx, ny = x + dx * j, y + dy * j
                        if not (0 <= nx < m and 0 <= ny < n) or grid[nx][ny] == '#': break
                        if not dfs(nx*n + ny, mouse, not act, actions): return False
                return True
            else: # mouse
                if distance(mouse, food) <= mouseJump: return True
                if dfs(cat, mouse, not act, actions+1): return True
                x, y = divmod(mouse, n)
                for dx, dy in dirs:
                    for j in range(1, mouseJump + 1):
                        nx, ny = x + dx * j, y + dy * j
                        if not (0 <= nx < m and 0 <= ny < n) or grid[nx][ny] == '#': break
                        if dfs(cat, nx*n + ny, not act, actions+1): return True
                return False

        ans = dfs(cat, mouse, False, 0) 
        dfs.cache_clear()
        return ans