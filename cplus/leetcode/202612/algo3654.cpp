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
   
};