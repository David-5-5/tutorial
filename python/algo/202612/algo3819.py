from typing import List


class Solution:
    def rotateElements(self, nums: List[int], k: int) -> List[int]:
        n = len(nums)
        ans, idx = [0] * n, []
        for i, v in enumerate(nums):
            if v < 0:
                ans[i] = v
            else: idx.append(i)
        
        m = len(idx)
        if m:
            for i, oid in enumerate(idx):
                nid = idx[(i-k)%m]
                ans[nid] = nums[oid]
        return ans