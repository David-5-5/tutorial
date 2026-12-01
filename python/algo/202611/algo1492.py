class Solution:
    def kthFactor(self, n: int, k: int) -> int:
        if k == 1: return 1
        x = 1
        for f in range(2, n+1):
            if n % f == 0: x += 1
            if x == k: return f
        return -1
        