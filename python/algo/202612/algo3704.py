from functools import cache


class Solution:
    def countNoZeroPairs(self, n: int) -> int:
        # 自行解答 递归 + 分类讨论
        sn = list(map(int, str(n)))
        m = len(sn)

        def is_single(r: int, carry: bool) -> int:
            if r < 0: return 0
            for i in range(r, -1, -1):
                if i == 0: return 1
                d = sn[i]
                if d == 0: 
                    if not carry: return 0
                elif d == 1:
                    if carry: return 0
                else:
                    if carry: carry = False

        @cache
        def dfs(i: int, carry: bool) -> int:
            d = sn[i]
            if i == 0: return d + 1 - carry if m > 1 else d - 1
            if carry:
                if d == 0:  # 9
                    return 8 * dfs(i-1, True) + 2 * is_single(i-1, True)
                else:
                    d-= 1

            res = 0
            if d == 0: return 9 * dfs(i-1, True)
            else:
                if d-1:
                    res += (d-1) * dfs(i-1, False)
                if 9 - d:
                    res += (9-d) * dfs(i-1, True)
                if i<m-1: res += 2 * is_single(i-1, False)
            return res

        return dfs(len(sn) - 1, False)

if __name__ == "__main__":
    print(Solution().countNoZeroPairs(11))