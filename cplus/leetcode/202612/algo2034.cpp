#include <bits/stdc++.h>
using namespace std;

class StockPrice {
private:
    map<int, int> prices;
    multiset<int> sPrices;
public:
    StockPrice() {
        
    }
    
    void update(int timestamp, int price) {
        if (prices.count(timestamp)) {
            auto & org = prices[timestamp];
            auto it = sPrices.find(org); sPrices.erase(it);
        }   
        prices[timestamp] = price;
        sPrices.emplace(price);
    }
    
    int current() {
        return prices.rbegin()->second;
    }
    
    int maximum() {
        return *sPrices.rbegin();
    }
    
    int minimum() {
        return *sPrices.begin();
    }
};

/**
 * Your StockPrice object will be instantiated and called as such:
 * StockPrice* obj = new StockPrice();
 * obj->update(timestamp,price);
 * int param_2 = obj->current();
 * int param_3 = obj->maximum();
 * int param_4 = obj->minimum();
 */