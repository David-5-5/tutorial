#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> numSmallerByFrequency(vector<string>& queries, vector<string>& words) {
        vector<int> cnt(12);
        for (auto & w : words) {
            sort(w.begin(), w.end()); int c = 0, i=1;
            while (i < w.length() && w[i] == w[0])  {
                c ++; i++;
            }
            cnt[c] ++;
        }
        for (int i=9; i; i--) cnt[i] += cnt[i+1];

        vector<int> ans;
        for (auto & q: queries) {
            sort(q.begin(), q.end()); int c = 0, i=1;
            while (i < q.length() && q[i] == q[0])  {
                c ++; i++;
            }
            ans.emplace_back(cnt[c+1]);
        }
        return ans;    
    }
};