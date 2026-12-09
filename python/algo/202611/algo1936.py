from ast import List


class Solution:
    def addRungs(self, rungs: List[int], dist: int) -> int:
        ans = 0
        rungs = [0] + rungs

        for i in range(1, len(rungs)):
            h = rungs[i] - rungs[i-1]
            if h > dist:
                ans += (h + dist- 1) // dist -1
        return ans