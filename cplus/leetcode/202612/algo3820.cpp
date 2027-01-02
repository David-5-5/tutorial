#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int specialNodes(int n, vector<vector<int>>& edges, int x, int y, int z) {
        vector<int> dx(n, INT_MAX), dy(n, INT_MAX), dz(n, INT_MAX);

        vector<vector<int>> g(n, vector<int>());
        for (auto & e : edges) {
            auto & u = e[0], v = e[1];
            g[u].push_back(v); g[v].push_back(u);
        }

        auto distance = [&](int u, vector<int>& du) {
            du[u] = 0;
            queue<pair<int, int>> q; q.emplace(u, 0);
            while (!q.empty()) {
                auto [ui, d] = q.front(); q.pop();
                for (auto uj: g[ui]) {
                    if (du[uj] < INT_MAX) continue;
                    du[uj] = d + 1; q.emplace(uj, du[uj]);
                }
            }
        };

        distance(x, dx);distance(y, dy);distance(z, dz);
        
        int ans = 0;
        for (int u=0; u<n; u++) {
            long long x_2 = 1LL * dx[u] * dx[u], y_2 = 1LL * dy[u] * dy[u], z_2 = 1LL * dz[u] * dz[u];
            if (x_2 + y_2 == z_2 || x_2 + z_2 == y_2 || + y_2 + z_2 == x_2) ans ++;
        }

        return ans;    
    }
};