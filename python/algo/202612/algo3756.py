from typing import List


class Solution:
    def sumAndMultiply(self, s: str, queries: List[List[int]]) -> List[int]:
        n, mod = len(s), 10 ** 9 + 7
        pres, prod, non_zero = [0] * (n + 1), [1] * (n+1), [0] * (n+1)

        for i in range(n):
            d = int(s[i])
            pres[i+1] = pres[i] + d
            non_zero[i+1] = non_zero[i] + (1 if d else 0)
            prod[i+1] = (prod[i] * 10 + d) % mod if d else prod[i]
        
        ans = []
        for l, r in queries:
            cnt = non_zero[r+1] - non_zero[l]
            if cnt == 0:
                ans.append(0)
                continue
            range_sum = pres[r+1] - pres[l]
            x = (prod[r+1] - prod[l] * pow(10, cnt, mod)) % mod
            ans.append(range_sum * x % mod)
        return ans
