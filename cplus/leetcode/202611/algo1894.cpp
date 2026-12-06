#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int chalkReplacer(vector<int>& chalk, int k) {
        long long tot = accumulate(chalk.begin(), chalk.end(), 0LL);
        
        long long pres = 0; int n = chalk.size();
        for (int i=0; i<n; i++) {
            pres += chalk[i];
            int rem = k % tot;
            if (rem < pres) return i;
        }
        return -1;
    }
};