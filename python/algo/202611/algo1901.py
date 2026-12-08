class Solution:
    def findPeakGrid(self, mat: list[list[int]]) -> list[int]:
        m, n = len(mat), len(mat[0])
        
        l, r = -1, m
        while l + 1 < r:
            mid = (l + r) // 2
            mx_val, mx_c = 0, 0
            for c in range(n):
                if mat[mid][c] > mx_val:
                    mx_val = mat[mid][c]
                    mx_c = c
            if (mid == 0 or mx_val > mat[mid-1][mx_c]) and (mid + 1 == m or mx_val > mat[mid+1][mx_c]):
                return [mid, mx_c]
            elif mid and mx_val < mat[mid-1][mx_c]:
                r = mid
            else: l = mid

