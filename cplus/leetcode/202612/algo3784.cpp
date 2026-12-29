#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long minCost(string s, vector<int>& cost) {
        long long ans = LONG_MAX; int n = s.length();
        
        for (int ch=0; ch<26; ch++) {
            long long res = 0;
            for (int i=0; i<n; i++) {
                if (s[i]-'a' != ch) res += cost[i];
            }
            ans = min(ans, res);
        }
        return ans;
    }

    long long minCost2(string s, vector<int>& cost) {
        long long tot = 0; int n = s.length();
        vector<long long> grps(26);
        for (int i=0; i<n; i++) {
            tot += cost[i];
            grps[s[i]-'a'] += cost[i];
        }
        return tot - ranges::max(grps);
    }    
};