from collections import defaultdict, deque
from typing import List


class Solution:
    def findHighAccessEmployees(self, access_times: List[List[str]]) -> List[str]:
        access_times.sort(key=lambda p: p[1])
        prev_access = defaultdict(deque)
        def to_int(t: str) -> int:
            return int(t[:2]) * 60 + int(t[2:])

        ans = set()
        for name, time in access_times:
            if name in ans: continue
            prev_access[name].append(to_int(time))
            while prev_access[name][-1] - prev_access[name][0] >= 60:
                prev_access[name].popleft()
            if len(prev_access[name]) == 3: ans.add(name)

        return list(ans)