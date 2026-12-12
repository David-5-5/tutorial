from typing import List


class Solution:
    def pivotArray(self, nums: List[int], pivot: int) -> List[int]:
        pre, mid, suf = [], [], []
        for v in nums:
            if v < pivot:
                pre.append(v)
            elif v == pivot:
                mid.append(v)
            else: suf.append(v)
        return pre + mid + suf