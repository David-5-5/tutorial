from typing import List


class Solution:
    def largestPerimeter(self, nums: List[int]) -> int:
        nums.sort()

        pres, ans = nums[0] + nums[1], 0
        for side in nums[2:]:
            if pres > side:
                ans = pres + side
            pres += side
        return ans if ans else -1