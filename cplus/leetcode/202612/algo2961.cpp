#include <bits/stdc++.h>
using namespace std;

long long pow(long long base, int exp, int modulo)
{
    base %= modulo;
    long long res = 1;
    while (exp > 0)
    {
        if (exp & 1)
            res = res * base % modulo;
        base = base * base % modulo;
        exp >>= 1;
    }
    return res;
}

class Solution {
public:
    vector<int> getGoodIndices(vector<vector<int>>& variables, int target) {
        vector<int> ans; int n = variables.size();
        for (int i=0; i<n; i++) {
            auto var = variables[i];
            int a = var[0], b = var[1], c = var[2], m = var[3];
            if (pow(pow(a, b, 10), c, m) == target) ans.emplace_back(i);
        }
        return ans;
    }
};