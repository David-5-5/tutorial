#include <bits/stdc++.h>
using namespace std;

class Solution {
public:

    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        // 2026 复习
        // 任务按照 endTime 排序
        // 状态转移方程定义 dp[i] 表示 i（从 1 开始) 个任务为结束时 结束时间 及 profile
        // dp[i+1] = max(dp[i], dp[j] + profit[i]) j 任务的结束时间 <= i 任务的开始时间
        int n = startTime.size(), idx[n];
        iota(idx, idx+n, 0);
        sort(idx, idx + n, [&](int i, int j) {
            return endTime[i] < endTime[j];
        });
        vector<int> dp_t(n+1), dp_p(n+1);   // 冗余 dp_t(n+1)

        for (int i=0; i<n; i++) {
            auto id = idx[i];
            dp_t[i+1] = endTime[id];
            auto j = upper_bound(dp_t.begin(), dp_t.begin()+i+1, startTime[id]) - dp_t.begin() - 1;
            dp_p[i+1] = max(dp_p[i], dp_p[j] + profit[id]);
        }
        
        return dp_p[n];
    }
    
};
