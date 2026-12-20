#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> topStudents(vector<string>& positive_feedback, vector<string>& negative_feedback, vector<string>& report, vector<int>& student_id, int k) {
        unordered_set<string> h_positive, h_negative; vector<int> scores;

        for (auto pos: positive_feedback) h_positive.emplace(pos);
        for (auto neg: negative_feedback) h_negative.emplace(neg);

        for (auto & rep: report) {
            int i = 0, score = 0, n = rep.length();
            while (i < n) {
                auto j = i + 1;
                while (j < n && rep[j] != ' ') j++;
                auto fb = rep.substr(i, j-i);
                if (h_positive.count(fb)) score += 3;
                else if (h_negative.count(fb)) score -= 1;
                
                i = j + 1;
            }
            scores.emplace_back(score);
        }
        int m = report.size(), idx[m];
        iota(idx, idx + m, 0);
        sort(idx, idx+m, [&](const auto & i, const auto & j) {
            if (scores[i] == scores[j]) return student_id[i] < student_id[j];
            return scores[i] > scores[j];
        });

        vector<int> ans(k);
        for (int i=0; i<k; i++) ans[i] = student_id[idx[i]];
        return ans;
    }
};