from functools import cache
from math import gcd
from typing import List


class Solution:
    def countSequences(self, nums: List[int], k: int) -> int:
        n = len(nums)

        @cache
        def dfs(i: int, x: int, y: int) -> int:
            if i == n:
                return x == y * k
            
            res = dfs(i+1, x, y)
            d = gcd(x * nums[i], y)
            res += dfs(i+1, x*nums[i] // d, y // d)
            d = gcd(x, y * nums[i])
            res += dfs(i+1, x // d, y *nums[i] // d)
            return res
        return dfs(0, 1, 1)
