from math import floor, sqrt


class Solution:
    def bestCoordinate(self, towers: list[list[int]], radius: int) -> list[int]:
        mx_x = max([x for x, _, _ in towers]) + 1 + radius
        mx_y = max([y for _, y, _ in towers]) + 1 + radius
        ans_x, ans_y, mx_strn = 0, 0, 0
        for x in range(mx_x):
            for y in range(mx_y):
                strn = 0
                for u, v, q in towers:
                    dsqr = (x - u) * (x - u) + (y - v) * (y - v)
                    if dsqr <= radius * radius:
                        strn += floor(q/(1 + sqrt(dsqr)))

                if strn > mx_strn:
                    mx_strn = strn
                    ans_x, ans_y = x, y
        return [ans_x, ans_y]