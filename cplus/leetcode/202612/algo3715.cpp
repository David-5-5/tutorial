#include <bits/stdc++.h>
using namespace std;

// 完全平方数版本
set<int> squares;
int init = [] {
    int i = 1;
    while (true) {
        squares.emplace(i*i); i++;
        if (i * i > 100489) break;
    }
    return 0;
}();

class Solution {
public:
    long long sumOfAncestors(int n, vector<vector<int>>& edges, vector<int>& nums) {
        // 自行解答
        unordered_map<int, int> cnt; long long ans = 0;

        vector<vector<int>> g(n);
        for (const auto& edge : edges) {
            int u = edge[0], v = edge[1];
            g[u].push_back(v);
            g[v].push_back(u);
        }

        auto dfs = [&](this auto&& dfs, int u, int fa) -> void {
            auto val = nums[u];
            auto it = squares.lower_bound(val);
            while (*it > 1 and val > 1) {
                if (val % *it == 0) {
                    val /= *it;
                    it = squares.lower_bound(val);
                } else it --;
            }
            ans += cnt[val];
            cnt[val] ++;
            for (auto v: g[u]) {
                if (v == fa) continue;
                dfs(v, u);
            }
            cnt[val] --;
        };

        dfs(0, -1);
        return ans;        
    }
};


// 质数版本
const int N = 317;
vector<int> primes;
auto init = [] {
    vector<bool> is_primes(N, true);
    is_primes[0] = false; is_primes[1] = false;
    for (int i=2; i<N; i++) {
        if (!is_primes[i]) continue;
        for (int j=i*i; j<N; j+=i) {
            is_primes[j] = false;
        }
    }
    for (int i=2; i<N; i++) if (is_primes[i]) primes.emplace_back(i);

    return 0;
}();

class Solution {
public:
    long long sumOfAncestors(int n, vector<vector<int>>& edges, vector<int>& nums) {
        // 自行解答
        unordered_map<int, int> cnt;  long long ans = 0;

        vector<vector<int>> g(n);
        for (const auto& edge : edges) {
            int u = edge[0], v = edge[1];
            g[u].push_back(v);
            g[v].push_back(u);
        }

        auto dfs = [&](this auto&& dfs, int u, int fa) -> void {
            auto val = nums[u];
            for (auto p: primes) {
                auto sq = p * p;
                if (sq > val) break;
                while (val % sq == 0) val /= sq;
            }
            ans += cnt[val];
            cnt[val] ++;
            for (auto v: g[u]) {
                if (v == fa) continue;
                dfs(v, u);
            }
            cnt[val] --;
        };

        dfs(0, -1);
        return ans;        
    }
};