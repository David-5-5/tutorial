from typing import List


class Solution:
    def maximumAND(self, nums: List[int], k: int, m: int) -> int:
        mx_len, n = (max(nums) + k).bit_length(), len(nums)

        ans = 0
        for i in range(mx_len-1, -1, -1):
            res = ans | 1 << i
            supl = [0] * n
            for i, v in enumerate(nums):
                j = (res & ~v).bit_length() 
                mask = (1 << j) - 1         #  求 mask 是关键
                supl[i] = (res & mask) - (v & mask)
            
            supl.sort()
            if sum(supl[:m]) <= k:
                ans = res

        return ans