class Solution:
    def areSentencesSimilar(self, sentence1: str, sentence2: str) -> bool:
            s1, s2 = sentence1.split(), sentence2.split()
            i, j, m, n = 0, 0, len(s1), len(s2)
            while i < m and i < n and s1[i] == s2[i]: i += 1
            while j < m-i and j < n-i and s1[-j-1] == s2[-j-1]: j+=1

            return i + j == min(m, n)

