from typing import List


class Solution:
    def partitionString(self, s: str) -> List[str]:
        segs, seg = set(), ""
        for ch in s:
            seg += ch
            if seg not in segs:
                segs.add(seg)
                seg = ""
        return list(segs)