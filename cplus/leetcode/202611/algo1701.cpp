#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    double averageWaitingTime(vector<vector<int>>& customers) {
        int n = customers.size();
        long long avail = 0, ans = 0;
        for (auto & cus : customers) {
            auto arr = cus[0], t = cus[1];
            auto end = max(avail, (long long)arr) + t;
            ans += end - arr;
        }
        return 1.0 * ans / n;
    }
};