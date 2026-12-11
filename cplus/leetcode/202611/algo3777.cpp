#include <bits/stdc++.h>
using namespace std;

class Solution {
public:
    vector<int> minDeletions(string s, vector<vector<int>>& queries) {
        int n = s.length();
        // 参考 oi-wiki 线段树模板 
        // 线段树节点值 l r block, A = 1 B = 0, 连续的 1 或 0 为 1 个block
        // 叶子节点 l = r = 1/0 block = 1， 区间合并 ll, rr , block=lblock + rblock - (lr==rl) ? 1: 0
        vector<tuple<int, int, int>> tree(4 * n);   
        auto maintain = [&] (tuple<int, int, int> lrange, tuple<int, int, int> rrange) -> tuple<int, int, int> {
            auto ll = get<0>(lrange), lr = get<1>(lrange), lb=get<2>(lrange);
            auto rl = get<0>(rrange), rr = get<1>(rrange), rb=get<2>(rrange);
            return {ll, rr, lb + rb - (lr==rl?1:0)};
        };

        auto build = [&] (this auto&& build, int start, int end, int p) -> void {
            if (start == end) {
                int val = (s[start] == 'A')? 1: 0;
                tree[p] = {val, val, 1};  
                return;
            }
            int m = (start + end) >> 1;

            build(start, m, p*2+1);
            build(m + 1, end, p*2+2);
            tree[p] = maintain(tree[p*2+1], tree[p*2+2]);
        };
        

        auto update = [&] (this auto&& update, int j, int start, int end, int p) -> void {
            if (j == start && j == end) {
                auto val = get<0>(tree[p]);
                tree[p] = {val^1, val^1, 1};    // 反转
                return;
            }
            int m = (start + end) >> 1;

            if (j <= m)
                update(j, start, m, p*2+1);
            else
                update(j, m + 1, end, p*2+2);
            tree[p] = maintain(tree[p*2+1], tree[p*2+2]);
        };

        auto query = [&](this auto&& query, int l, int r, int s, int t, int p) -> tuple<int, int, int> {
            if (l <= s && t <= r) {
                return tree[p];
            }
            int m = (t + s) >> 1;
            if (r <= m)
                return query(l, r, s, m, p * 2 + 1);
            else if (l > m)
                return query(l, r, m + 1, t, p * 2 + 2);
            else 
                return maintain(query(l, r, s, m, p * 2 + 1), query(l, r, m + 1, t, p * 2 + 2));
        };

        // 参考 oi-wiki 
        build(0, n-1, 0);

        vector<int> ans;
        for (auto & q: queries) {
            if (q[0] == 1) {
                auto j = q[1]; update(j, 0, n-1, 0);
            } else {
                auto l = q[1], r = q[2];
                if (l == r) ans.emplace_back(0);
                else {
                    auto result = query(l, r, 0, n-1 , 0);
                    ans.emplace_back(r-l+1 - get<2>(result));
                }
            }
        }
        return ans;
    }
};

int main() {
    vector<vector<int>> queries = {{2,1,2},{1,1},{2,0,2}};
    Solution().minDeletions("ABA", queries);
}