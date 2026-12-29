#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    string lexSmallestAfterDeletion(string s) {
        vector<int> cnt(26); vector<char> st;

        for (auto & ch: s) cnt[ch-'a'] ++;
        s += '#';
        for (auto ch : s) {
            while (!st.empty() && cnt[st.back()-'a']>1 && st.back() > ch) {
                cnt[st.back()-'a'] --;
                st.pop_back();
            }
            st.emplace_back(ch);
        }
        string ans = "";
        for (auto ch:st) if (ch!='#') ans += ch;
        return ans;
    }
};