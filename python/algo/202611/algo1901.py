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

    def findPeakGrid2(self, mat: list[list[int]]) -> list[int]:
        # 参考题解，为了避免越界在 [0, n-2] 之间二分
        l, r = -1, len(mat) - 1
        while l + 1 < r:
            mid = (l + r) // 2
            mx_val = max(mat[mid])
            if mx_val < mat[mid+1][mat[mid].index(mx_val)]:
                l = mid
            else:
                r = mid
        return [r, mat[r].index(max(mat[r]))]