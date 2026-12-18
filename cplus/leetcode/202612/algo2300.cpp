#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> successfulPairs(vector<int>& spells, vector<int>& potions, long long success) {
        int n = spells.size(), m = potions.size(), idx[n];
        sort(potions.begin(), potions.end());

        iota(idx, idx+n, 0);
        sort(idx, idx + n, [&](int i, int j) {
            return spells[i] > spells[j];
        });

        int i = 0, j = 0; vector<int> ans(n);
        for (int i=0; i<n; i++) {
            auto id = idx[i], sp = spells[id];
            while (j < m && 1LL * sp * potions[j] < success) j ++;
            ans[id] = m - j;
        }   
        return ans;
    }
};