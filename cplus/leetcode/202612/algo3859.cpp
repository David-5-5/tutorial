#include <bits/stdc++.h>
using namespace std;

// 滑动窗口与双指针 - 求子数组个数 2.3.3 恰好型滑动窗口
class Solution {
public:
    long long countSubarrays(vector<int>& nums, int k, int m) {
        // 复习 2.3.3 恰好型滑动窗口
        // 参考题解 两个维度 应该构造定义找出恰好的部分
        // count 是计算至少子数组包含 limit 个不同的元素，同时用 k 个元素的出现次数至少为 m
        // count(k) - count(k+1) 才是所求答案
        int n = nums.size();

        auto count = [&](int limit) -> long long {
            unordered_map<int, int> cnt;
            int l = 0, good = 0; long long ans = 0;

            for (int r=0; r<n; r++) {
                auto cur = nums[r];
                cnt[cur] ++; if (cnt[cur] == m) good ++;

                while (cnt.size()>=limit && good >= k) {
                    auto prev = nums[l++];
                    if (cnt[prev] == m) good --;
                    if (--cnt[prev] == 0) cnt.erase(prev);
                }
                ans += l;
            }
            return ans;
        };
        return count(k) - count(k+1);
    }
};

int main() {
    vector<int> nums = {1,2,1,2,2};
    cout << Solution().countSubarrays(nums, 2, 2) << endl;
}