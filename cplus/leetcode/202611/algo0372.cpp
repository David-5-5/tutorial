#include <bits/stdc++.h>
using namespace std;

/**
 * According to Fermat's theorem, if m is a prime number, 
 * we can compute x^{n mod (m-1)} to speed up the algorithm
 * 带模算的快速幂
 */
long long pow(long long base, int exp, int modulo)
{
    base %= modulo;
    long long res = 1;
    while (exp > 0)
    {
        if (exp & 1)
            res = res * base % modulo;
        base = base * base % modulo;
        exp >>= 1;
    }
    return res;
}

class Solution {
public:
    int superPow(int a, vector<int>& b) {
        const int mod  = 1337;
        if (a == 1) return 1;

        int ans = 1, n = b.size();
        for (int i=n-1; i>=0; i--) {
            auto & x = b[i];
            ans = (ans * pow(a, x, mod)) % mod;
            a = pow(a, 10, mod);
        }
        return ans;
    }
};