#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string reverseWords(string s) {
        unordered_set<char> vowels = {'a', 'e', 'i', 'o', 'u'}; s += " ";
        int f_cnt = -1, cnt = 0, n = s.length();
        string ans = "", word = "";
        
        for (int i=0; i<n; i++) {
            if (s[i] == ' '){
                if (f_cnt == -1)  f_cnt = cnt;

                if (ans != "" && cnt == f_cnt) reverse(word.begin(), word.end());
                ans += word + " "; cnt = 0; word = "";
            } else {
                word += s[i];
                if (vowels.count(s[i])) cnt ++;
            }
        }
        return ans.substr(0, n-1);
    }
};