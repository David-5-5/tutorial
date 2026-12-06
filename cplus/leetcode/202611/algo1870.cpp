#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minSpeedOnTime(vector<int>& dist, double hour) {
        int n = dist.size();
        if (n > ceil(hour)) return -1;
        auto check = [&](int limit) -> bool {
            int res = 0;
            for (int i=0; i<n-1; i++) {
                if (res >= hour) return false;
                res += (dist[i] + limit - 1) / limit;
            }
            return res + 1.0 * dist[n-1] / limit <= hour;
        };

        int l = 0, r = 1e7 + 1;
        while (l + 1 < r) {
            auto mid = (l + r) / 2;
            (check(mid)? r: l) = mid;
        }

        return r;
    }
};