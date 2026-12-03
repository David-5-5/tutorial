#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string getSmallestString(int n, int k) {
        string ans;

        for (int i=0; i<n; i++) {
            int ch = max(1, min(26, k - (n - i - 1)));
            k -= ch;
            ans += ch - 1 + 'a';
        }
        reverse(ans.begin(), ans.end());
        return ans;        
    }
};