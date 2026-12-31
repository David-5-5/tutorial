#include <bits/stdc++.h>
using namespace std;


int Solution() {
    // 极致输入加速（比ios::sync_with_stdio更快）
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin.exceptions(ios::badbit | ios::failbit);

    int n; cin >> n;
    int m = (int) log2(n) + 1;
    vector<int> a(n), b(n);
    for (int i=0; i<n; i++) cin >> a[i];
    for (int i=0; i<n; i++) cin >> b[i];
    
    // sparse table 稀疏表 SP 表 SP表
    vector st_mx(m+1, vector<int>(n));
    vector st_mn(m+1, vector<int>(n));
    for (int i=0; i<n; i++) {
        st_mx[0][i] = a[i]; st_mn[0][i] = b[i];
    }
    for (int j=1; j<=m; j++) {
        for (int i=0; i + (1 << j) <= n; i++) {
            st_mx[j][i] = max(st_mx[j-1][i], st_mx[j-1][i+(1<<(j-1))]);
            st_mn[j][i] = min(st_mn[j-1][i], st_mn[j-1][i+(1<<(j-1))]);
        }
    }

    long long ans = 0;
    for (int i=0; i<n; i++) {
        if (st_mx[0][i] > st_mn[0][i]) continue;
        int l, r;
        if (st_mx[0][i] == st_mn[0][i]) l = i;
        else {
            int left = i-1, right = n;
            while (left + 1 < right) {
                auto mid = (left + right) / 2;
                int s = log2(mid-i+1);
                auto mx = max(st_mx[s][i], st_mx[s][mid-(1<<s)+1]);
                auto mn = min(st_mn[s][i], st_mn[s][mid-(1<<s)+1]);
                if (mx < mn) left = mid;
                else right = mid;
            }
            l = left + 1;
        }
        auto  left = i-1, right = n;
        while (left + 1 < right) {
            auto mid = (left + right) / 2;
            int s = log2(mid-i+1);
            auto mx = max(st_mx[s][i], st_mx[s][mid-pow(2,s)+1]);
            auto mn = min(st_mn[s][i], st_mn[s][mid-pow(2,s)+1]);
            if (mx <= mn) left = mid;
            else right = mid;
        }
        r = left;
        ans += r - l + 1;        
    }

    
    cout << ans << endl;
    return 0;
}


int main() {
    // 极致输入加速（比ios::sync_with_stdio更快）
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin.exceptions(ios::badbit | ios::failbit);

    int n; cin >> n;
    int m = (int) log2(n) + 1;
    vector<int> a(n), b(n);
    for (int i=0; i<n; i++) cin >> a[i];
    for (int i=0; i<n; i++) cin >> b[i];
    
    // sparse table 稀疏表
    vector st_mx(m+1, vector<int>(n));
    vector st_mn(m+1, vector<int>(n));
    for (int i=0; i<n; i++) {
        st_mx[0][i] = a[i]; st_mn[0][i] = b[i];
    }
    for (int j=1; j<=m; j++) {
        for (int i=0; i + (1 << j) <= n; i++) {
            st_mx[j][i] = max(st_mx[j-1][i], st_mx[j-1][i+(1<<(j-1))]);
            st_mn[j][i] = min(st_mn[j-1][i], st_mn[j-1][i+(1<<(j-1))]);
        }
    }

    long long ans = 0;
    for (int i=0; i<n; i++) {
        auto find = [&](int target) -> int {
            int left = i-1, right = n;
            while (left + 1 < right) {
                auto mid = (left + right) / 2;
                int s = log2(mid-i+1);
                auto mx = max(st_mx[s][i], st_mx[s][mid-(1<<s)+1]);
                auto mn = min(st_mn[s][i], st_mn[s][mid-(1<<s)+1]);
                if (mx - mn < target) left = mid;
                else right = mid;
            }
            return left;
        };        
        if (st_mx[0][i] > st_mn[0][i]) continue;

        auto l = find(0), r = find(1);
        ans += r - l;        
    }
    cout << ans << endl;
    return 0;
}


