#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minimumLevels(vector<int>& possible) {
        int tot = 0, pres = 0, n = possible.size();
        for (auto &v: possible) if (v == 1) tot ++; else tot --;

        for (int i=0; i<n-1; i++) {
            if (possible[i] == 1) pres ++; else pres --;
            if (pres > tot - pres) return i+1;
        }

        return -1;
    }
};