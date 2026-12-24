from math import comb


class Solution:
    def nthSmallest(self, n: int, k: int) -> int:
        # 自行解答
        pres, zero = 0, -1
        while True:
            zero += 1
            cur = comb(zero+k-1,zero)
            if cur + pres == n:
                ans = 0
                for i in range(k):
                    ans |= 1 << (i + zero)
                return ans
            elif cur + pres > n:

                return (1 << (k+zero-1)) + self.nthSmallest(n-pres, k-1)
            else: pres += cur
    
    
    def nthSmallest(self, n: int, k: int) -> int:
        # 试填法
        ans = 0
        for i in range(49, -1, -1):
            c = comb(i, k)  # 第 i 位填 0 的方案数
            if n > c:
                ans |= 1 << i
                n -= c
                k -= 1
                if k == 0: return ans
