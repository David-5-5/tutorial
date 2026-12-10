from functools import cache
from typing import List


class Solution:
    def scoreOfStudents(self, s: str, answers: List[int]) -> int:
        gt = lambda op1, op2: op2 == '+' or op1 == '*'
        epr, st_opr, st_opd = s + '+', [], []
        for ch in epr:
            if '0' <= ch <= '9':
                st_opd.append(ord(ch) - ord('0'))
            else: # operator
                while st_opr and gt(st_opr[-1], ch):
                    op = st_opr.pop()
                    opd1 = st_opd.pop()
                    if op == '*':
                        st_opd[-1] *= opd1
                    else: st_opd[-1] += opd1
                st_opr.append(ch)
            
        n, correct = len(s), st_opd[-1]
         
        @cache
        def dfs(l: int, r: int) -> set:
            if r - l == 1: return set([ord(s[l]) - ord('0')])

            res = set()
            for m in range(l+1, r, 2):
                lset = dfs(l, m)
                rset = dfs(m+1, r)
                for x in lset:
                    for y in rset:
                        if s[m] == '*':
                            if x * y <= 1000: res.add(x * y)
                        else:
                            if x + y <= 1000: res.add(x + y)
            return res
        
        partial, ans = dfs(0, n), 0
        dfs.cache_clear()

        for a in answers:
            if a == correct: ans += 5
            elif a in partial: ans += 2
        return ans