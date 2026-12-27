class Solution:
    def compareBitonicSums(self, nums: list[int]) -> int:
        diff, d, n = 0, 1, len(nums)
        for i, v in enumerate(nums):
            if d == 1 and i < n-1 and v > nums[i+1]:
                d = -1
                continue
            diff += d * v

        if diff == 0: return -1
        elif diff > 0: return 0
        else: return 1