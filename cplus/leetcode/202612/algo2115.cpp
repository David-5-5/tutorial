#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<string> findAllRecipes(vector<string>& recipes, vector<vector<string>>& ingredients, vector<string>& supplies) {
        set<string> h_supplies(supplies.begin(), supplies.end());
        
        unordered_map<string, int> h_recipes; int n = recipes.size();
        for (int i=0; i<n; i++) h_recipes[recipes[i]] = i;
        
        // recipes 之间建立拓扑关系
        vector<int> outdgr(n); vector<vector<int>> deps(n);
        for (int i=0; i<n; i++) {
            for (auto& ing : ingredients[i]) {
                if (h_recipes.count(ing)) {
                    outdgr[i] ++;       // 依赖的 recipe 数量加 1
                    deps[h_recipes[ing]].emplace_back(i);
                }
            }
        }
        
        deque<int> que; set<string> ans;
        for (int i=0; i<n; i++) if (outdgr[i] == 0) que.emplace_back(i);
        while (!que.empty()) {
            auto x = que.front(); que.pop_front();
            bool hasAllIng = true;
            for (auto & ing: ingredients[x]) {
                if (h_supplies.count(ing) || ans.count(ing)) continue;
                hasAllIng = false; break;
            }
            if (hasAllIng) {
                ans.emplace(recipes[x]);
                for (auto y : deps[x]) {
                    outdgr[y] --;
                    if (outdgr[y] == 0) que.push_back(y);
                }
            }
        }

        return vector(ans.begin(), ans.end());
    }
};