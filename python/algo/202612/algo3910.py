class Solution:
    def evenSumSubgraphs(self, nums: list[int], edges: list[list[int]]) -> int:
        # 自行解答，枚举各个状态
        ans, n = 0, len(nums)
        g = [[] for _ in range(n)]
        for u, v in edges:
            g[u].append(v)
            g[v].append(u)

        for mask in range(1, 1 << n):

            cnt = 0
            for i in range(n):
                if (mask >> i) & 1 and nums[i]:
                    cnt += 1
            if cnt % 2: continue

            vis = [False] * n
            def dfs(u: int) :
                for v in g[u]:
                    if vis[v]: continue
                    if mask >> v & 1:
                        vis[v] = True
                        dfs(v)

            for i in range(n):
                if (mask >> i) & 1:
                    vis[i] = True
                    dfs(i)
                    break
            
            for i in range(n):
                if (mask >> i) & 1 and not vis[i]: break
            else: ans += 1

        return ans        