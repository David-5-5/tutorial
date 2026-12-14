#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> executeInstructions(int n, vector<int>& startPos, string s) {
        int m = s.length(); vector<int> ans(m, 0);
        for (int i=0; i<m; i++) {
            ans[i] = m - i;
            int r = startPos[0], c = startPos[1];
            
            for (int j=i; j<m; j++) {
                if (s[j] == 'L') c --;
                else if (s[j] == 'R') c ++;
                else if (s[j] == 'U') r --;
                else r ++;
                if (r < 0 || r == n || c < 0 || c == n) {
                    ans[i] = j-i;
                    break;
                }
            } 
        }
        return ans;
    }
};