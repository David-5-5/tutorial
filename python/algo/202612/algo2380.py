class Solution:
    def secondsToRemoveOccurrences(self, s: str) -> int:
        # 参考题解，动态规划
        dp = pre0 = 0
        for ch in s:
            if ch == '0': pre0 += 1
            elif pre0: dp = max(dp + 1, pre0)
        return dp