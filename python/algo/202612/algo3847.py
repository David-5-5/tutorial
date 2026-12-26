from typing import List


class Solution:
    def scoreDifference(self, nums: List[int]) -> int:
        scores, cur = [0] * 2, 0

        for i, v in enumerate(nums):
            if nums[i] % 2: cur ^= 1
            if i % 6 == 5: cur ^= 1
            scores[cur] += nums[i]
        return scores[0] - scores[1]

