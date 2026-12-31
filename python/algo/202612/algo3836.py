from cmath import inf
from functools import cache
from typing import List


class Solution:
    def maxScore(self, nums1: List[int], nums2: List[int], k: int) -> int:
        # 自行解答 记忆化搜索
        n, m = len(nums1), len(nums2)

        @cache
        def dfs(i: int, j: int, K:int) -> int:
            if n-i < K or m-j < K: return -inf
            if K == 0: return 0

            res = nums1[i] * nums2[j] + dfs(i+1, j+1, K-1)
            res = max(res, dfs(i+1, j, K))
            res = max(res, dfs(i, j+1, K))
            return res

        return dfs(0, 0, k)