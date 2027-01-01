from itertools import accumulate


class Solution:
    def minCost(self, s: str, encCost: int, flatCost: int) -> int:
        # 自行解答 
        n = len(s)
        # pres = [0] * (n + 1)
        # for i, ch in enumerate(s):
        #     pres[i+1] = pres[i] + (1 if ch == '1' else 0)

        pres = list(accumulate(map(int, s), initial=0))

        # 不需 cache
        def dfs(l:int, r: int) -> int:
            x = pres[r] - pres[l]
            res = (r - l) * x * encCost if x else flatCost

            if x and (r - l) % 2 == 0:
                mid = (l + r) // 2
                res = min(res, dfs(l, mid) + dfs(mid, r))

            return res
        return dfs(0, n)
