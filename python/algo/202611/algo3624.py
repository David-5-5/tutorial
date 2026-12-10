from typing import List


class FenwickTree:
    def __init__(self, n):
        self.n = n
        self.tree = [0] * (n + 1)

    def update(self, i, delta):
        while i <= self.n:
            self.tree[i] += delta
            i += i & -i

    def query(self, i):
        result = 0
        while i > 0:
            result += self.tree[i]
            i -= i & -i
        return result

depth = [0] * 51
for i in range(2, 51):
    depth[i] = depth[i.bit_count()] + 1

class Solution:
    def popcountDepth(self, nums: List[int], queries: List[List[int]]) -> List[int]:
        n = len(nums)
        pop_dps = [0] * n
        for i, v in enumerate(nums):
            if v < 51:
                pop_dps[i] = depth[v]
            else:
                pop_dps[i] = depth[v.bit_count()] + 1
        
        ft = [FenwickTree(n) for _ in range(6)]

        for i, v in enumerate(pop_dps):
            ft[v].update(i+1, 1)

        ans = []
        for q in queries:
            if q[0] == 1:
                l, r, k = q[1], q[2], q[3]
                ans.append(ft[k].query(r+1) - ft[k].query(l))
            else:
                i, val = q[1], q[2]
                k = pop_dps[i]
                ft[k].update(i+1, -1)

                pop_dps[i] = k = (depth[val] if val < 51 else depth[val.bit_count()] + 1)

                ft[k].update(i+1, 1)
        
        return ans