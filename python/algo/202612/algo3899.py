from math import acos, degrees
from typing import List


class Solution:
    def internalAngles(self, sides: List[int]) -> List[float]:
        sides.sort()
        a, b, c = sides
        if a + b <= c:
            return []

        A = degrees(acos((b * b + c * c - a * a) / (b * c * 2)))
        B = degrees(acos((a * a + c * c - b * b) / (a * c * 2)))
        return [A, B, 180 - A - B]  # 小边对小角

