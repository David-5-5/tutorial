#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long minMaxSubarraySum(vector<int>& nums, int k) {
        // 复习 基础 907 三种写法
        long long ans = 0; int n = nums.size();

        auto minSum = [&]() -> long long {
            
            stack<int> st; vector<int> left(n, -1), right(n, n);
            for (int i=0; i<nums.size(); i++) {
                while (!st.empty() && nums[st.top()] >= nums[i]) {
                    right[st.top()] = i; st.pop();
                }
                if (!st.empty()) left[i] = st.top();
                st.emplace(i);
            }
            long long res = 0;
            for (int i=0; i<n; i++) {
                auto l = min(i-left[i], k), r = min(right[i]-i, k);
                if (l + r - 1 <= k) {
                    res += 1LL * nums[i] * l * r;
                } else {
                    res += 1LL * nums[i] * r * (k+1-r);
                    res += 1LL * nums[i] * (l+r-1-k) * (r-1 + k+1-l) / 2;
                }
            }
            return res;
        };

        ans += minSum();
        for (auto & v: nums) v = -v;
        ans -= minSum();
        return ans;
    }
};