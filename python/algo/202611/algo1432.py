class Solution:
    def maxDiff(self, num: int) -> int:
        snum, mx_x, mn_x, mn_y = str(num), -1, -1, 0
        ans = 0

        for i, ch in enumerate(snum):
            d  = ord(ch) - ord('0')
            if mx_x == -1 and d != 9:
                mx_x = d
            mx_d = d if mx_x == -1 or mx_x != d else 9
            if mn_x == -1:
                if d > 1:
                    mn_x, mn_y = d, 1 if i == 0 else 0
            mn_d = d if mn_x == -1 or mn_x != d else mn_y

            ans = ans * 10 + mx_d - mn_d
        
        return ans