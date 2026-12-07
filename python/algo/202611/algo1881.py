class Solution:
    def maxValue(self, n: str, x: int) -> str:
        sign = 1
        if n[0] == '-': sign = -1
        
        i  = 0 if sign == 1 else 1

        while i < len(n):
            if (ord(n[i]) - ord('0')) * sign < x * sign: break
            i += 1
        return n[:i] + str(x) + n[i:]
