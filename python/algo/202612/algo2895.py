import heapq
from typing import List


class Solution:
    def minProcessingTime(self, processorTime: List[int], tasks: List[int]) -> int:
        tasks.sort(reverse=True)
        processorTime.sort()
        n, ans = len(processorTime), 0
        
        for i in range(n):
            ans = max(ans, processorTime[i] + tasks[4*i])
        return ans