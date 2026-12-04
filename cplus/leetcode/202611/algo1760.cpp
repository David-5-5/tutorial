#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumSize(vector<int>& nums, int maxOperations) {

        auto check = [&](int limit) -> bool {
            int ops = 0;
            for (auto & v : nums) {
                if (ops > maxOperations) return false;
                ops += (v + limit - 1) / limit - 1;
            }
            return ops <= maxOperations;
        };
        int l = 0, r = 1e9 + 1;

        while (l + 1 < r) {
            auto mid = (l + r) / 2;
            (check(mid)? r : l) = mid;
        }
        return r;   
    }
};