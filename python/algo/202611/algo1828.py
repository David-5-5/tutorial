from typing import List


class Solution:
    def countPoints(self, points: List[List[int]], queries: List[List[int]]) -> List[int]:
        ans = []
        for q in queries:
            x1, y1, r = q[0], q[1], q[2]
            ans.append(0)
            for p in points:
                x2, y2 = p[0], p[1]
                if (x1 - x2) * (x1 - x2) + (y1 - y2)*(y1 - y2) <= r *r:
                    ans[-1] += 1
        return ans
