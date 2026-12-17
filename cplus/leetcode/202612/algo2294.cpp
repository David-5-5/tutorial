#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int partitionArray(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());

        int ans = 0, i = 0, n = nums.size();
        while (i < n) {
            auto j = i + 1;
            while (j < n && nums[i] + k >= nums[j]) j ++;

            i = j; ans ++;
        }
        return ans;

    }
};