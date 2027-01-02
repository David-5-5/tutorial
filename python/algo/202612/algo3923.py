from typing import List

class Solution:
    def minGenerations(self, points: List[List[int]], target: List[int]) -> int:
        h_points, k, size = set(map(tuple, points)), 0, len(points)

        while True:
            if tuple(target) in h_points: return k
            points = list(h_points)
            for i in range(size):
                for j in range(i+1, size):
                    x, y, z = (points[i][0] + points[j][0])//2, (points[i][1] + points[j][1])//2, (points[i][2] + points[j][2])//2
                    h_points.add((x, y, z))
        
            if size == len(h_points): return -1
            size, k = len(h_points), k + 1

