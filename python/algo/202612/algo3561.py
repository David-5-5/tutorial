class Solution:
    def resultingString(self, s: str) -> str:
        st = []
        for ch in s:
            if len(st) and (ord(st[-1]) - ord(ch)) % 26 in (1, 25):
                st.pop()
            else:
                st.append(ch)
