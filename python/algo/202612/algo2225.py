from collections import defaultdict
from typing import List


class Solution:
    def findWinners(self, matches: List[List[int]]) -> List[List[int]]:
        losed = defaultdict(int)

        for w, l in matches:
            losed[w] += 0
            losed[l] += 1
        
        ans = [[] for _ in range(2)]
        for k, v in losed.items():
            if v == 0: ans[0].append(k)
            elif v == 1: ans[1].append(k)
        ans[0].sort()
        ans[1].sort()
        return ans
