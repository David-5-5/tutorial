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
    
