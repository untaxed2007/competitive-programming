#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int N = 1000005;
const ll MOD = 1e9 + 7; // must be prime and > N

ll fact[N], inv_fact[N];

ll power(ll b, ll e, ll m = MOD) { // binary exponentiation O(log2e)
    ll r = 1;
    b %= m;
    while (e > 0) {
        if (e & 1) r = r * b % m;
        b = b * b % m;
        e >>= 1;
    }
    return r;
}

void precompute() { // O(N) fermat algo to calc inv modulo
    fact[0] = 1;
    for (int i = 1; i < N; i++) fact[i] = fact[i - 1] * i % MOD;

    inv_fact[N - 1] = power(fact[N - 1], MOD - 2); 
    for (int i = N - 1; i > 0; i--)
        inv_fact[i - 1] = inv_fact[i] * i % MOD;  
}

ll nCr(int n, int r) { // O(1)
    if (r < 0 || r > n) return 0;
    return fact[n] * inv_fact[r] % MOD * inv_fact[n - r] % MOD;
}

int main() {
    precompute();
}
