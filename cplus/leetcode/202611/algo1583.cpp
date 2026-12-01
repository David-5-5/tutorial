#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    int unhappyFriends(int n, vector<vector<int>>& preferences, vector<vector<int>>& pairs) {
        // 哈希版
        unordered_map<int, int> p_maps;
        unordered_map<int, int> p_orders;
        for (auto &p: pairs) {
            auto u = p[0], v = p[1];
            p_maps[u] = v; p_maps[v] = u;
        }
        for (int x=0; x<n; x++) {
            for (int i=0; i<n-1; i++) {
                auto & y = preferences[x][i];
                p_orders[x*501+y] = i;
            }
        }
        int ans = 0;
        for (int x=0; x<n; x++) {
            auto y = p_maps[x];
            for (int i=0; i<n-1; i++) {
                auto & u = preferences[x][i];
                if (u == y) break;
                auto v = p_maps[u];
                if (p_orders[u*501+x] < p_orders[u*501+v]) {
                    ans ++; break;
                }
            }
        }
        return ans;
    }

    int unhappyFriends(int n, vector<vector<int>>& preferences, vector<vector<int>>& pairs) {
        // 数组版
        vector<int> p_maps(n);
        vector p_orders(n, vector<int>(n));
        for (auto &p: pairs) {
            auto u = p[0], v = p[1];
            p_maps[u] = v; p_maps[v] = u;
        }
        for (int x=0; x<n; x++) {
            for (int i=0; i<n-1; i++) {
                auto & y = preferences[x][i];
                p_orders[x][y] = i;
            }
        }
        int ans = 0;
        for (int x=0; x<n; x++) {
            auto y = p_maps[x];
            for (int i=0; i<n-1; i++) {
                auto & u = preferences[x][i];
                if (u == y) break;
                auto v = p_maps[u];
                if (p_orders[u][x] < p_orders[u][v]) {
                    ans ++; break;
                }
            }
        }
        return ans;
    }    
};