#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& inventory, int orders) {
        const int mod = 1e9 + 7;
        long long ans = 0; int n = inventory.size();
        sort(inventory.rbegin(), inventory.rend());

        for (int i=0; i<n; i++) {
            if (orders == 0) break;
            auto w = i + 1;
            auto h = (w == n)?inventory[i]: inventory[i]-inventory[i+1];
            if (1LL * w * h <= orders) {
                ans += 1LL * w * h * (2 * inventory[i] - h + 1) / 2;
                orders -= w * h;
            } else {
                int h_top = orders / w;
                ans += 1LL * w * h_top * (2 * inventory[i] - h_top + 1) / 2;
                auto left = orders - w * h_top;
                ans += 1LL * left * (inventory[i] - h_top);
                orders = 0;
            }
            ans = ans % mod;
        }

        return ans % mod;        
    }
};