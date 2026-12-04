#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int countPairs(vector<int>& deliciousness) {
        const int mod = 1e9 + 7;
        unordered_map<int, int> cnt;
        long long ans = 0;
        for (auto & d : deliciousness) {
            for (int p=0; p<=21; p++) {
                auto val = (1 << p) - d;
                if (val >=0 && cnt.count(val))
                    ans += cnt[val]; 
            }
            cnt[d] ++;
        }
        return ans % mod;
    }
};