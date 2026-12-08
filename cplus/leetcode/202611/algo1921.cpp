#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int eliminateMaximum(vector<int>& dist, vector<int>& speed) {
        priority_queue<int, vector<int>, greater<>> pq;

        int n = dist.size();
        for (int i=0; i<n; i++) {
            auto & d = dist[i], & s = speed[i];
            pq.emplace((d + s - 1) / s);
        }

        int ans = 0;
        for (int t=0; t<n; t++) {
            auto mi = pq.top(); pq.pop();
            if (mi > t) ans += 1;
            else break;
        }

        return ans;
    }

    int eliminateMaximum2(vector<int>& dist, vector<int>& speed) {
        int n = dist.size();
        vector<int>  mins(n);
        for (int i=0; i<n; i++) {
            auto & d = dist[i], & s = speed[i];
            mins[i] = (d + s - 1) / s;
        }
        sort(mins.begin(), mins.end());

        int ans = 0;
        for (int t=0; t<n; t++) {
            if (mins[t] > t) ans += 1;
            else break;
        }

        return ans;
    }    
};