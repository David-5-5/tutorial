#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    long long countOfSubstrings(string word, int k) {
        set<char> vowels = {'a', 'e', 'i', 'o', 'u'};

        int n = word.length();
        auto count = [&] (int limit) -> long long {
            unordered_map<char,int> v_cnt;
            long long ans = 0;
            int l = 0, cnt = 0; 
            for (int r=0; r<n; ++r) {
                if (!vowels.count(word[r])) cnt += 1;
                else v_cnt[word[r]] += 1;

                while (v_cnt.size()==5 && cnt >= limit) {
                    if (!vowels.count(word[l])) cnt --;
                    else {
                        v_cnt[word[l]] --;
                        if (v_cnt[word[l]] == 0) v_cnt.erase(word[l]);
                    }
                    l+=1;
                }
                ans += l;
            }
            return ans;            
        };
        return count(k) - count(k+1);
    }
};