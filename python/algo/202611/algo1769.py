from typing import List


class Solution:
    def minOperations(self, boxes: str) -> List[int]:
        # 暴力
        n = len(boxes)
        ans = [0] * n

        for i, v in enumerate(boxes):
            if v == '0': continue
            for j in range(n):
                ans[j] += abs(i-j)
        return ans

