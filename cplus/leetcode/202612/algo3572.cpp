#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maxSumDistinctTriplet(vector<int>& x, vector<int>& y) {
        int n = x.size(), idx[n];
        iota(idx, idx+n, 0);
        sort(idx, idx + n, [&](int i, int j) {
            return y[i] < y[j];
        });
        int i=n-3, j=n-2, k = n-1;
        while (i>=0 && x[idx[j]] == x[idx[k]]) {j--; i--;}
        while (i>=0 && (x[idx[i]] == x[idx[j]] || x[idx[i]] == x[idx[k]])) i--;

        return i<0? -1 : y[idx[i]] + y[idx[j]] + y[idx[k]];   
    }
};