#include <bits/stdc++.h>
using namespace std;

class LockingTree {
private:
    int n;
    vector<int> par;
    vector<vector<int>> g;
    vector<int> states;
public:
    LockingTree(vector<int>& parent) : n(parent.size()), par(parent), g(n), states(n) {
        for (int i = 1; i<n; i++) {
            auto p = par[i];
            g[p].emplace_back(i);
        }
    }
    
    bool lock(int num, int user) {
        if (states[num]) return false;
        return states[num] = user;
    }
    
    bool unlock(int num, int user) {
        if (states[num] != user) return false;
        states[num] = 0; return true;
    }
    
    bool upgrade(int num, int user) {
        bool sati = true;
        auto p = num;
        while (sati && p != -1) {
            if (states[p] != 0) sati = false;
            p = par[p];
        }
        if (!sati) return sati;
        auto check = [&](this auto&& check, int u) -> bool {
            if (states[u]) return true;
            for (auto &v: g[u]) {
                if (check(v)) return true;
            }
            return false;
        };
        sati = check(num);
        if (!sati) return sati;

        states[num] = user;
        auto unlockchr = [&](this auto&& unlockchr, int u) -> void {
            for (auto &v: g[u]) {
                states[v] = 0;
                unlockchr(v);
            }
        };        
        unlockchr(num);
        return sati;
    }
};

/**
 * Your LockingTree object will be instantiated and called as such:
 * LockingTree* obj = new LockingTree(parent);
 * bool param_1 = obj->lock(num,user);
 * bool param_2 = obj->unlock(num,user);
 * bool param_3 = obj->upgrade(num,user);
 */