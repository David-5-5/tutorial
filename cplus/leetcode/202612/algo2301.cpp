#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // 暴力查找 set<string>
        int n = s.length(), m = sub.length();
        set<string> hash_mapping;                           // 2103 ms
        // unordered_map<char, set<char>> hash_mapping;     //  417 ms
        // vector<set<char>> hash_mapping(128);             //  299 ms
        for (auto & mapp: mappings) {
            auto u = mapp[0], v = mapp[1];
            hash_mapping.emplace(string(1, u)+v);
        }

        for (int i=0; i<n-m+1; i++) {
            bool found = true;
            for (int j=0; j<m; j++) {
                if (s[i+j]!=sub[j] && !hash_mapping.count(string(1, sub[j])+s[i+j])) {
                    found = false; break;
                }
            }

            if (found) return true;
        }

        return false;    
    }

    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        // 暴力查找 使用 unordered_map<char, set<char>> / vector<set<char>>
        int n = s.length(), m = sub.length();
        // set<string> hash_mapping;                        // 2103 ms
        // unordered_map<char, set<char>> hash_mapping;     //  417 ms
        vector<set<char>> hash_mapping(128);                //  299 ms
        for (auto & mapp: mappings) {
            auto u = mapp[0], v = mapp[1];
            hash_mapping[u].emplace(v);
        }

        for (int i=0; i<n-m+1; i++) {
            bool found = true;
            for (int j=0; j<m; j++) {
                if (s[i+j]!=sub[j] && !hash_mapping[sub[j]].count(s[i+j])) {
                    found = false; break;
                }
            }

            if (found) return true;
        }

        return false;    
    }    
};