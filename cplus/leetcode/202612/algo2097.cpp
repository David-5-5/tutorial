#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        // 数对其实就是边，点重复，遍历所有边就是欧拉回路/路径
        // Hierholzer 算法 
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> in_degree, out_degree;
        for (auto p: pairs) {
            auto u = p[0], v = p[1];
            graph[u].emplace_back(v);
            in_degree[v] ++; out_degree[u] ++;
        }

        int start = pairs[0][0];
        for (const auto &[u, out]: out_degree) {
            if (in_degree[u]+1 == out) {
                start = u;
                break;
            }
        }

        vector<vector<int>> ans; ans.reserve(pairs.size());
        // auto dfs = [&](this auto&& dfs, int u) -> void { //TLE
        function<void(int)> dfs = [&](int u) {
            auto & vec = graph[u];
            while (!vec.empty()) {
                auto v = vec.back(); vec.pop_back();
                dfs(v);
                ans.push_back({u, v});
            }
            
        };
        dfs(start); 
        reverse(ans.begin(), ans.end()); return ans; 
    }

  
};