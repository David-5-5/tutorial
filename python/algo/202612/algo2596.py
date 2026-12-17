from typing import List


class Solution:
    def checkValidGrid(self, grid: List[List[int]]) -> bool:
        n = len(grid)
        tours = [(0,0)] * (n * n)
        for r, row in enumerate(grid):
            for c, t in enumerate(row):
                tours[t] = (r, c)
        
        if tours[0] != (0,0): return False
        for i in range(1, n*n):
            r1, c1 = tours[i-1]
            r2, c2 = tours[i]
            if (abs(r1 - r2) == 1 and abs(c1 - c2) == 2) or \
                (abs(r1 - r2) == 2 and abs(c1 - c2) == 1): continue
            return False
        
        return True