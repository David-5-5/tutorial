from collections import defaultdict
from typing import List


class Solution:
    def prefixConnected(self, words: List[str], k: int) -> int:
        groups = defaultdict(int)

        for word in words:
            if len(word) < k: continue
            groups[word[:k]] += 1
        
        return len([pre for pre, v in groups.items() if v > 1])