from collections import defaultdict
from typing import List


class Solution:
    def getLength(self, nums: List[int]) -> int:
        ans, n = 0, len(nums)
        for i in range(n):
            if n - i <= ans: break
            cnt, freq = defaultdict(int), defaultdict(int)
            for j in range(i, n):
                x = nums[j]
                if (cnt[x]) :
                    freq[cnt[x]] -= 1
                    if freq[cnt[x]] == 0:
                        del freq[cnt[x]]
                cnt[x] += 1
                freq[cnt[x]] += 1
                if len(cnt)==1: ans = max(ans, j-i+1)

                if len(freq)==2:
                    val = list(freq.keys())
                    if min(val) * 2 == max(val):
                        ans = max(ans, j-i+1)
                    
        return ans