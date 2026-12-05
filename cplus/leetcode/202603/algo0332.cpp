#include <bits/stdc++.h>
using namespace std;

// 图论算法 五、欧拉路径/欧拉回路
class Solution {
public:
    vector<string> findItinerary(vector<vector<string>>& tickets) {
        // 自行解答，复习 Hierholzer 算法
        unordered_map<string, multiset<string>> graph;
        for (auto t: tickets) {
            graph[t[0]].insert(t[1]);
        }

        vector<string> ans;
        auto dfs = [&](this auto&& dfs, string u) -> void {
            while (!graph[u].empty()) {
                auto v = *graph[u].begin(); graph[u].erase(graph[u].begin());
                dfs(v);
            }
            ans.emplace_back(u);
        };
        dfs("JFK"); 
        reverse(ans.begin(), ans.end()); return ans;
    }

    vector<string> findItinerary(vector<vector<string>>& tickets) {
        // 用 vector 代替 multiset 性能更好
        unordered_map<string, vector<string>> graph;
        for (auto t: tickets) {
            graph[t[0]].emplace_back(t[1]);
        }

        for (auto &[_, t]: graph) sort(t.rbegin(), t.rend());

        vector<string> ans;
        auto dfs = [&](this auto&& dfs, string u) -> void {
            while (!graph[u].empty()) {
                auto v = graph[u].back(); graph[u].pop_back();
                dfs(v);
            }
            ans.emplace_back(u);
        };
        dfs("JFK"); 
        reverse(ans.begin(), ans.end()); return ans;        
    }    
};
