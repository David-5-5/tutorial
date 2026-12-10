from bisect import bisect_right
from typing import List


class Solution:
    def numberOfWeakCharacters(self, properties: List[List[int]]) -> int:
        properties.sort(reverse=True)
        n = len(properties)

        ans = 0
        st_att, st_def = [properties[0][0]], [properties[0][1]]
        
        for i in range(1, n):
            a, d = properties[i][0], properties[i][1]

            if d > st_def[-1]:
                st_att.append(a)
                st_def.append(d)
            else:
                inx = bisect_right(st_def, d)
                # a 可能等于 前序
                if inx < len(st_att) and a < st_att[inx]:
                    ans += 1
        return ans


    def numberOfWeakCharacters2(self, properties: List[List[int]]) -> int:
        properties.sort(key = lambda x: (-x[0], x[1])) # Att 递减 Def 递增

        ans = max_def = 0
        for _, def_  in properties:
            if def_ < max_def:
                ans += 1
            else: max_def = def_

        return ans
