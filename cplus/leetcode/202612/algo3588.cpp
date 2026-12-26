#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long maxArea(vector<vector<int>>& coords) {
        long long ans = 0;
        
        auto calc = [&](bool pall_x)  -> void {
            unordered_map<int, vector<int>> parell; 
            int mx_k = 0, mn_k = INT_MAX;
            for (auto & c : coords) {
                int key, val; 
                if (pall_x) {key = c[1]; val = c[0];}
                else {key = c[0]; val = c[1];}
                parell[key].emplace_back(val);
                mx_k = max(mx_k, key); mn_k = min(mn_k, key);
            }

            if (parell.size() < 2) return;

            for (auto& [k, val] : parell) {
                if (val.size() == 1) continue;
                int mx = 0, mn = INT_MAX;
                for (auto & v : val) {
                    mx = max(mx, v); mn = min(mn, v);
                }
                ans = max(ans, 1LL * (mx-mn) * (mx_k - k));
                ans = max(ans, 1LL * (mx-mn) * (k - mn_k));
            }
        };
        calc(true); calc(false);
        return ans == 0?-1:ans;   
        
    }
};