#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> findOriginalArray(vector<int>& changed) {
        int mx = 0, n = changed.size();
        if (n % 2) return {};
        
        for (auto v: changed) mx = max(mx, v);
        vector<int> cnt(mx + 1), ans;
        for (auto v: changed) cnt[v] ++;

        if (cnt[0] % 2) return {};
        for (int _=0; _<cnt[0]/2; _++) ans.emplace_back(0);
        for (int i=1; i<=mx; i++) {
            if (cnt[i]) {
                if (2 * i > mx || cnt[2 * i] < cnt[i]) return {};
                cnt[2*i] -= cnt[i];
                for (int _=0; _<cnt[i]; _++) ans.emplace_back(i);
            }
        }
        return ans;

    }
};