from typing import List


class Solution:
    def twoEditWords(self, queries: List[str], dictionary: List[str]) -> List[str]:
        ans = []
        for q in queries:
            for d in dictionary:
                cnt = sum([qc!=dc for qc, dc in zip(q, d)])
                if cnt <= 2:
                    ans.append(q)
                    break
        return ans
