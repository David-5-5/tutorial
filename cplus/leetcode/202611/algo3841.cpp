#include <bits/stdc++.h>
using namespace std;

template<typename T>
class FenwickTree {
    vector<T> tree;

public:
    // 使用下标 1 到 n
    FenwickTree(int n) : tree(n + 1) {}
    // a[i] 增加 val, 1 <= i <= n
    void update(int i, T val) {
        for (; i < tree.size(); i += i & -i) {
            tree[i] ^= val;
        }
    }
    // 求前缀和 a[1] + ... + a[i] 1 <= i <= n
    T pre(int i) const {
        T res = 0;
        for (; i > 0; i &= i - 1) { // i-= i&-i
            res ^= tree[i];
        }
        return res;
    }
    // 求区间和 a[l] + ... + a[r], 1 <= l <= r <= n
    T query(int l, int r) const {
        if (r < l) {
            return 0;
        }
        return pre(r) ^ pre(l - 1);
    }
};

class Solution {

    vector<int> depth;
    vector<vector<int>> pa;
public:
    // BEGIN 树上倍增 模板 - 接口方法 get_lca
    int get_kth_ancestor(int node, int k) {
        for (; k; k &= k - 1) {
            node = pa[node][countr_zero((unsigned) k)];
        }
        return node;
    }

    // 返回 x 和 y 的最近公共祖先（节点编号从 0 开始）
    int get_lca(int x, int y) {
        if (depth[x] > depth[y]) {
            swap(x, y);
        }
        y = get_kth_ancestor(y, depth[y] - depth[x]); // 使 y 和 x 在同一深度
        if (y == x) {
            return x;
        }
        for (int i = pa[x].size() - 1; i >= 0; i--) {
            int px = pa[x][i], py = pa[y][i];
            if (px != py) {
                x = px;
                y = py; // 同时往上跳 2^i 步
            }
        }
        return pa[x][0];
    }
    // END 树上倍增 模板 - 接口方法 get_lca

    vector<bool> palindromePath(int n, vector<vector<int>>& edges, string s, vector<string>& queries) {
        vector<vector<int>> g(n);
        for (auto& e : edges) {
            int x = e[0], y = e[1];
            g[x].emplace_back(y);
            g[y].emplace_back(x);
        }

        // BEGIN 树上倍增 模板 - 计算 pa depth
        int m = bit_width((unsigned) n); // n 的二进制长度
        depth.resize(n);
        pa.resize(n, vector<int>(m, -1));
        vector<int> ts_in(n), ts_out(n);
        int ts = 0;
        function<void(int, int)> dfs;
        dfs = [&, this](int x, int fa) -> void {
            ts ++; ts_in[x] = ts;
            pa[x][0] = fa;
            for (int i = 1; i < m; i++) {
                pa[x][i] = pa[x][i-1] == -1 ? -1 : pa[pa[x][i-1]][i-1];
            }            
            for (auto& y : g[x]) {
                if (y != fa) {
                    depth[y] = depth[x] + 1;
                    dfs(y, x);
                }
            }
            ts_out[x] = ts;
        };
        dfs(0, -1);

        FenwickTree<int> ft(n);
        for (int i=0; i<n; i++) {
            auto l = ts_in[i], r = ts_out[i], pos = s[i] - 'a';
            ft.update(l, 1<<pos);
            if (r + 1 <= n) ft.update(r+1, 1<<pos);
        }

        vector<bool> ans;
        for (auto & q: queries) {
            stringstream ss(q);
            string op; int x, y; char c; ss >> op;
            if (op == "query") {
                ss >> x >> y;
                int lca = get_lca(x, y);
                int xor_ = ft.pre(ts_in[x]) ^ ft.pre(ts_in[y]) ^ (1 << (s[lca] - 'a'));  
                if ((xor_ & xor_-1) == 0) ans.emplace_back(true);
                else ans.emplace_back(false);
            } else { // update
                ss >> x >> c;
                auto old_pos = s[x] - 'a';
                auto new_pos = c - 'a'; s[x] = c;
                auto l = ts_in[x], r = ts_out[x];
                ft.update(l, (1<<old_pos) ^ (1<<new_pos));
                if (r + 1 <= n) ft.update(r + 1, (1<<old_pos) ^ (1<<new_pos));
            }
        }
        return ans;
    }
};

int main() {
    vector<vector<int>> edges = {{0,1}, {0,2}};
    vector<string> queries = {"query 2 2"};
    Solution().palindromePath(3, edges, "jjh", queries);
}