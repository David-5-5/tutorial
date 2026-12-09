#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int minCost(vector<int>& startPos, vector<int>& homePos, vector<int>& rowCosts, vector<int>& colCosts) {
        int r_b = startPos[0], r_e = homePos[0], c_b = startPos[1], c_e = homePos[1];

        int cost = 0;
        int step = r_e >= r_b?1:-1;
        while(r_b != r_e) {
            r_b += step; cost += rowCosts[r_b];
        }
        step = c_e >= c_b?1:-1;
        while(c_b != c_e) {
            c_b += step; cost += colCosts[c_b];
        }
        return cost;
    }
};