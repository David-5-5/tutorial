class Solution:
    def findPeakElement(self, nums: list[int]) -> int:
        # 由于 nums[-1] = nums[n] = -inf
        # 可以假设 nums 是一个山峰，先递增后递减，三个数递增向有右查找，三个数递减，向左查找
        l, r, n = -1, len(nums) + 1, len(nums)

        while l + 1 < r:
            m = (l + r) // 2

            if (m == 0 or nums[m-1] < nums[m]) and (m+1 == n or nums[m] > nums[m+1]):
                return m
            elif (m == 0 or nums[m-1] < nums[m]) and (m+1 == n or nums[m] < nums[m+1]):
                l = m
            else: r = m
