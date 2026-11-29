from typing import List


class Solution:
    def maxNumberOfFamilies(self, n: int, reservedSeats: List[List[int]]) -> int:
        seat1, seat2, seat3 = set([2,3,4,5]), set([4,5,6,7]), set([6,7,8,9])
        ans = n * 2
        reservedSeats.sort()
        i, m = 0, len(reservedSeats)
        while i < m:
            row, rows = reservedSeats[i][0], set()
            rows.add(reservedSeats[i][1])
            while i+1 < m and reservedSeats[i+1][0] == row:
                i += 1
                rows.add(reservedSeats[i][1])
            avail = 0
            if not (rows & seat1):
                avail += 1
                rows |= seat1
            if not (rows & seat2):
                avail += 1
                rows |= seat2
            if not (rows & seat3):
                avail += 1
            ans -= 2 - avail
            i += 1
        return ans
