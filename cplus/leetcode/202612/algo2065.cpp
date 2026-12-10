#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int maximalPathQuality(vector<int>& values, vector<vector<int>>& edges, int maxTime) {
        // 自行解答
        int ans = values[0], n = values.size();
        
        vector<vector<pair<int, int>>> g(n);
        for (auto e: edges) {
            int &u = e[0], &v = e[1], &t = e[2];
            g[u].emplace_back(v, t), g[v].emplace_back(u, t);
        }
        
        vector<int> path; path.emplace_back(0);
        // 暴力回溯 time >= 10 maxTime <= 100 path 最多 10 个节点
        auto dfs = [&](this auto&& dfs, int u, int time) -> void {
            if (time > maxTime) return;
            if (u == 0 && time) {
                set<int> vis(path.begin(), path.end()); int res = 0;
                for (auto it=vis.begin(); it!=vis.end(); it ++) res += values[*it];
                ans = max(ans, res);
            }
            for (const auto &[v, t] : g[u]) {
                path.emplace_back(v);
                dfs(v, time + t);
                path.pop_back();
            }
        };
        dfs(0, 0);
        return ans;   
    }

};