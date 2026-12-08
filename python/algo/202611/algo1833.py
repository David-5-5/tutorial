from sortedcontainers import SortedDict


class Solution:
    def maxIceCream(self, costs: list[int], coins: int) -> int:
        sd = SortedDict() 
        for c in costs:
            if c in sd: sd[c] += 1
            else: sd[c] = 1

        ans = 0
        for cost, cnt in sd.items():
            if coins < cost: break
            d = min(coins // cost, cnt)
            ans += d
            coins -= d * cost
        return ans

    def maxIceCream2(self, costs: list[int], coins: int) -> int:
        mx = max(costs) + 1
        sd = [0] * mx
        for c in costs:
            sd[c] += 1

        ans = 0
        for cost, cnt in enumerate(sd):
            if cnt == 0: continue
            if coins < cost: break
            d = min(coins // cost, cnt)
            ans += d
            coins -= d * cost
        return ans    