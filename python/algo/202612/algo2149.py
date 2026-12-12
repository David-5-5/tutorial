from typing import List


class Solution:
    def rearrangeArray(self, nums: List[int]) -> List[int]:
        i, j, n = 0, 0, len(nums)
        ans = []
        for _ in range(n // 2):
            while nums[i] < 0: i += 1
            ans.append(nums[i])
            i += 1
            while nums[j] > 0: j += 1
            ans.append(nums[j])
            j += 1
        return ans