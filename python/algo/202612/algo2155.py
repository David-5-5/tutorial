from typing import List


class Solution:
    def maxScoreIndices2(self, nums: List[int]) -> List[int]:
        n = len(nums)
        pre0, pre1 = [0] * (n+1), [0] * (n+1)

        for i, v in enumerate(nums):
            pre0[i+1] = pre0[i] + (1 if v == 0 else 0)
            pre1[i+1] = pre1[i] + (1 if v == 1 else 0)
        
        mx, ans = 0, []
        for i in range(n+1):
            score = (pre0[i]-pre0[0]) + (pre1[n] - pre1[i])
            if score == mx:
                ans.append(i)
            elif score > mx:
                mx = score
                ans = [i]
        
        return ans

    def maxScoreIndices2(self, nums: List[int]) -> List[int]:
        presum = best = 0
        # ans 为历史最大值的下标
        ans = [0]

        for i, num in enumerate(nums):
            if num == 0:
                presum += 1
                if presum > best:
                    best = presum
                    ans = [i + 1]
                elif presum == best:
                    ans.append(i + 1)
            else:
                presum -= 1
        
        return ans
