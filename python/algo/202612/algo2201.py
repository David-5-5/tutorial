from typing import List


class Solution:
    def digArtifacts(self, n: int, artifacts: List[List[int]], dig: List[List[int]]) -> int:
        h_dig = set()
        for r, c in dig:
            h_dig.add((r, c))
        
        ans = 0
        for r1, c1, r2, c2 in artifacts:
            diged = True
            for r in range(r1, r2+1):
                for c in range(c1, c2 + 1):
                    if (r, c) not in h_dig:
                        diged = False
                        break
                    if not diged: break
            if diged: ans += 1
        return ans

