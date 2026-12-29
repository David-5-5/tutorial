#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<long long> mergeAdjacent(vector<int>& nums) {
        vector<long long> ans;
        for (long long v: nums) {
            while (!ans.empty() && ans.back() == v) {
                v += ans.back(); ans.pop_back();
            }
            ans.emplace_back(v);
        }
        return ans;
    }
};