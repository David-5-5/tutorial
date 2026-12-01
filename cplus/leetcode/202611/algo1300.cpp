#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int findBestValue(vector<int>& arr, int target) {
        sort(arr.begin(), arr.end()); int n = arr.size();
        vector<int> pres(n + 1);
        for (int i=0; i<n; i++) pres[i+1] = pres[i] + arr[i];

        int i = 0, neaest = INT_MAX, ans = 0;
        for (int val = 0; val <= arr.back(); val ++ ) {
            while (i<n && arr[i] <= val) i++;
            auto cand = abs(pres[i] + val * (n-i) - target);
            if (cand < neaest) {
                neaest = cand, ans = val;
            }
        }
        return ans;
        
    }
}; 