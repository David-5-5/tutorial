#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long minArraySum(vector<int>& nums, int k) {
        // 自行解答 前缀和 -> DP
        // 代码比较冗余
        int n = nums.size(); vector<long long> pres(n+1);
        unordered_map<int, int> pos;pos[0] = 0;
        for (int i=0; i<n; i++) {
            pres[i+1] = pres[i] + nums[i];
            auto m = pres[i+1] % k;
            // 起初记录最小的 pos[m] = i 贪心局部最小 有错
            if (!pos.count(m)) pos[m] = i+1;
        }

        vector<long long> dp(n+1); unordered_map<int, long long> mn_dp;
        for (int i=1; i<=n; i++) {
            dp[i] = dp[i-1] + nums[i-1];
            auto m = pres[i] % k;
            if (pos.count(m)) {
                if (mn_dp.count(m)) // 贪心失败后引入
                    dp[i] = min(dp[i], mn_dp[m]);   
                else dp[i] = min(dp[i], dp[pos[m]]); 
                mn_dp[m] = dp[i];
            }
            
        }
        return dp[n];
    }

    long long minArraySum2(vector<int>& nums, int k) {
        // 自行解答 优化 minArraySum
        // 去掉无效的 pos, [**关键点**] mn_dp[m] 记录 m = pres % k 出现过的最小的 dp[i+1]
        // 用 mn_dp 使用 vector 替换 unordered_map
        // 以 pres 前缀和变量 替换 前缀和数组
        int n = nums.size(); long long pres = 0;
        vector<long long> dp(n+1); vector<long long> mn_dp(k, -1); mn_dp[0] = 0;

        for (int i=0; i<n; i++) {
            pres += nums[i];
            dp[i+1] = dp[i] + nums[i];
            auto m = pres % k;
            if (mn_dp[m] != -1) {
                dp[i+1] = min(dp[i+1], mn_dp[m]);
            }
            mn_dp[m] = dp[i+1];         
        }

        return dp[n];
    }    
};