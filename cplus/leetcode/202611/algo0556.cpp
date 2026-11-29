#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int nextGreaterElement(int n) {
        // 下一个排列 next_permutation
        // 手写下一个排列参见 leetcode 31
        auto val = n;
        vector<int> arr;
        while (val) {
            arr.emplace_back(val % 10);
            val /= 10;
        }
        
        reverse(arr.begin(), arr.end());
        next_permutation(arr.begin(), arr.end());

        long long cand = 0;
        for (auto v: arr) {
            cand = cand * 10 + v;
        }
        if (cand > INT_MAX) return -1;
        if (cand > n) return cand;

        return -1; 
    }


};