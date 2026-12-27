#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long numGoodSubarrays(vector<int>& nums, int k) {
        long long ans = 0, pres = 0;
        unordered_map<int, long long> cnt; cnt[0] = 1;

        for (auto & v: nums) {
            pres += v; auto rem = pres % k;
            ans += cnt[rem]; cnt[rem] ++;
        }
    
        // 参考题解 nums非递减，减去相同的数字组成可以正常 k 的数量，相同的数量仅保留 1
        int i = 0, n = nums.size();
        while (i < n) {
            auto j = i;
            while (j<n && nums[i]==nums[j]) j ++;
            int d = k / gcd(k, nums[i]);
            // d 个 nums[i] 可整除 k，2d, 3d, ....
           for (int t=d; t<j-i; t+=d) {
                // 一共有 j-i-t+1 个，减去重复的
                ans -= max(0, j-i-t); 
            }
            i = j; 
        }
        return ans;      
    }
};