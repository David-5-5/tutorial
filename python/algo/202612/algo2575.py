from typing import List


class Solution:
    def divisibilityArray(self, word: str, m: int) -> List[int]:
        rem, div = 0, []
        for ch in word:
            rem = (rem * 10 + (ord(ch) - ord('0'))) % m

            if rem: div.append(0) 
            else: div.append(1)
            
        return div