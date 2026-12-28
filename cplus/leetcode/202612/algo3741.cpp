#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumDistance(vector<int>& nums) {
        unordered_map<int, vector<int>> grp; int n = nums.size();
        for (int i=0; i<n; i++) {
            grp[nums[i]].emplace_back(i);
        }
        int ans = INT_MAX;
        for (auto &[_, idx] : grp) {
            if (idx.size() < 3) continue;
            for (int i=2; i<idx.size(); i++)
                ans = min(ans, 2 * (idx[i] - idx[i-2]));
        }

        return ans == INT_MAX? -1: ans;
    }
};