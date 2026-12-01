class Solution:
    def arrangeWords(self, text: str) -> str:
        words = text.split()
        words[0] = words[0][0].lower() + words[0][1:]
        words.sort(key = lambda p:len(p))
        words[0] = words[0][0].upper() + words[0][1:]
        return " ".join(words)