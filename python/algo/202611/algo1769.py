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

    def minOperations(self, boxes: str) -> List[int]:
        # 前后缀
        n = len(boxes)
        ans = [0] * n

        cost, ball = 0, 0
        for i, v in enumerate(boxes):
            ans[i] = cost
            if v == '1': ball += 1
            cost += ball

        cost, ball = 0, 0
        for i in range(n-1, -1, -1):
            ans[i] += cost
            if boxes[i] == '1': ball += 1
            cost += ball
       
        return ans
