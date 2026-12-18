from collections import defaultdict
from itertools import pairwise
from typing import List


class Solution:
    def minimumSeconds(self, nums: List[int]) -> int:
        pos = defaultdict(list)
        for i, v in enumerate(nums):
            pos[v].append(i)
        
        n = ans = len(nums)

        for _, p in pos.items():
            p.append(p[0] + n)
            mx = max([j-i for i, j in pairwise(p)])

            ans = min(ans, mx // 2)
        return ans
            