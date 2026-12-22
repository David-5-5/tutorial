from collections import defaultdict
from typing import List


class Solution:
    def countPairs(self, words: List[str]) -> int:
        cnt, ans = defaultdict(int), 0

        for word in words:
            diff, s = (ord('a') - ord(word[0])) % 26, ""
            for ch in word:
                s += (chr(ord('a') + (ord(ch) + diff) % 26))
            ans += cnt[s]
            cnt[s] += 1
                
        return ans