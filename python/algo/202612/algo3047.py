from typing import List


class Solution:
    def largestSquareArea(self, bottomLeft: List[List[int]], topRight: List[List[int]]) -> int:
        max_size = 0
        for i, ((bx, by), (tx, ty)) in enumerate(zip(bottomLeft, topRight)):
            # 剪枝，优化巨大
            if tx - bx <= max_size or ty - by <= max_size: continue

            for j in range(i):
                bx2, by2 = bottomLeft[j]
                tx2, ty2 = topRight[j]

                width = min(tx, tx2) - max(bx, bx2)
                height = min(ty, ty2) - max(by, by2)
                max_size = max(max_size, min(width, height))
        return max_size * max_size