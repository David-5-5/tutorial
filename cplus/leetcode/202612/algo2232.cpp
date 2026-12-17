#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string minimizeResult(string expression) {
        string op1, op2; 

        for (auto i=0; i<expression.length(); i++) if (expression[i] == '+') {
            op1 = expression.substr(0, i);
            op2 = expression.substr(i+1);
        }

        auto m = op1.length(), n = op2.length();
        
        int mn = INT_MAX; string ans;
        for (int i=0; i<m; i++) {
            int l1 = i==0?1:stoi(op1.substr(0, i));
            int l2 = stoi(op1.substr(i));
            for (int j=n; j; j--) {
                int r2 = stoi(op2.substr(0, j));
                int r1 = j==n?1:stoi(op2.substr(j));
                if (l1 * (l2 + r2) * r1 < mn) {
                    mn = l1 * (l2 + r2) * r1;
                    ans = op1.substr(0, i) + '(' + op1.substr(i) + "+" + op2.substr(0, j) + ")" + op2.substr(j);
                }
            }
        }
        return ans;
        
    }
};