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

