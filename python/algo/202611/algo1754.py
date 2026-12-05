class Solution:
    def largestMerge(self, word1: str, word2: str) -> str:
        m, n = len(word1), len(word2)

        i, j, ans = 0, 0, ""
        while i < m or j < n:
            if i < m and word1[i:] > word2[j:]:
                ans += word1[i]
                i += 1
            else:
                ans += word2[j]
                j += 1

        return ans
