class Solution:
    def maxConsecutive(self, bottom: int, top: int, special: list[int]) -> int:
        special.sort()
        special = [bottom-1] + special + [top+1]

        n, ans = len(special), 0
        for i in range(1, n):
            d = special[i] - special[i-1] - 1
            if d > ans: ans = d
        return ans
        