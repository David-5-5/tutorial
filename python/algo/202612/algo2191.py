from typing import List


class Solution:
    def sortJumbled(self, mapping: List[int], nums: List[int]) -> List[int]:
        m_nums = []

        for num in nums:
            s = str(num)
            val = 0
            for ch in s:
                d = ord(ch) - ord('0')
                val = val * 10 + mapping[d]
            m_nums.append(val)
        
        return [org for org, _ in sorted(zip(nums, m_nums), key=lambda p:p[1])]