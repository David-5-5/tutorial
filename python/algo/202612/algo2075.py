class Solution:
    def decodeCiphertext(self, encodedText: str, rows: int) -> str:
        n = len(encodedText)
        if rows == 1 or n == 0: return encodedText
        cols = n // rows
        limit = max(0, cols - rows) + 2
        ans = []
        for c in range(limit):
            for r in range(rows):
            
                if r + c >= cols: break
                ans += encodedText[r*cols + r + c]
        
        while ans[-1] == ' ': ans.pop()

        return "".join(ans)        