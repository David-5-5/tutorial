from typing import List


class Solution:
    def dividePlayers(self, skill: List[int]) -> int:
        skill.sort()
        n, pairSum, ans = len(skill), skill[0] + skill[-1], 0

        for i in range(n//2):
            if pairSum != skill[i] + skill[-1-i]: return -1
            ans += skill[i] * skill[-1-i]

        return ans