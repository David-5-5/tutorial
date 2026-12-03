from collections import defaultdict
from typing import List


class Solution:
    def tupleSameProduct(self, nums: List[int]) -> int:
        prods, n = defaultdict(int), len(nums)

        ans = 0
        for i in range(n):
            for j in range(i+1, n):
                prod = nums[i] * nums[j]
                ans += prods[prod]
                prods[prod] += 1
        return ans * 8
        