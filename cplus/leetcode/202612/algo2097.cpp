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

    vector<vector<int>> validArrangement2(vector<vector<int>>& pairs) {
        // 递归改递推 Hierholzer 迭代版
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
        vector<int> q = {start};
        while (!q.empty()) {
            int u = q.back();

            auto it = graph.find(u);
            if (it != graph.end() && !it->second.empty()) {
                int v = it->second.back();
                it->second.pop_back();
                q.push_back(v);            // 等价于 dfs(v)：压栈“进入子调用”
            } else {
                q.pop_back();              // 等价于 dfs(u) 返回
                if (!q.empty()) {
                    ans.push_back({q.back(), u});  // 等价于 dfs(v) 返回后 push({u, v})
                }
            }
        }

        reverse(ans.begin(), ans.end()); return ans; 
    }    
};