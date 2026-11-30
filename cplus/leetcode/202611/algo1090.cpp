#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int largestValsFromLabels(vector<int>& values, vector<int>& labels, int numWanted, int useLimit) {
        unordered_map<int, int> cnt; int n = values.size();
        int i = 0, selected = 0, ans = 0, idx[n]; 

        iota(idx, idx+n, 0);
        sort(idx, idx + n, [&](int i, int j) {
            return values[i] > values[j];
        });
        while (i < n && selected < numWanted) {
            auto & v = values[idx[i]], & l = labels[idx[i]];
            if (!cnt.count(l) || cnt[l] < useLimit) {
                ans += v; cnt[l] ++; selected ++;
            }
            i++;
        }
        return ans;
        
    }
};