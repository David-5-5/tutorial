#include <bits/stdc++.h>
using namespace std;

class ThroneInheritance {
private:
    unordered_map<string, vector<string>> edges;
    string king;
    unordered_set<string> deads;
public:
    ThroneInheritance(string kingName) : king(kingName){
        
    }
    
    void birth(string parentName, string childName) {
        edges[parentName].emplace_back(childName);
    }
    
    void death(string name) {
        deads.emplace(name);
    }
    
    vector<string> getInheritanceOrder() {
        vector<string> ans;
        auto dfs = [&](this auto&& dfs, string u) -> void {
            if (!deads.count(u)) ans.emplace_back(u);
            for (auto v : edges[u]) dfs(v);
        };
        dfs(king);
        return ans;
    }
};

/**
 * Your ThroneInheritance object will be instantiated and called as such:
 * ThroneInheritance* obj = new ThroneInheritance(kingName);
 * obj->birth(parentName,childName);
 * obj->death(name);
 * vector<string> param_3 = obj->getInheritanceOrder();
 */