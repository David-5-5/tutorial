class Solution:
    def maxBottlesDrunk(self, numBottles: int, numExchange: int) -> int:
        ans = empty = numBottles
        while empty >= numExchange:
            empty -= numExchange - 1
            ans += 1
            numExchange += 1

        return ans