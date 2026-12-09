class Solution:
    def removeOccurrences(self, s: str, part: str) -> str:
        i = s.find(part)
        if i == -1 : return s
        subs = s[0:i] + s[i+len(part):]
        return self.removeOccurrences(subs, part)
