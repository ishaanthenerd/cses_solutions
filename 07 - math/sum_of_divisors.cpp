#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr ll MOD = 1e9 + 7;
 
/*
SOLUTION

the naive idea is to add i * freq for i = 1, ..., N where freq = floor(N / i)
to make this faster, split into two parts: 
- group terms together when freq = 1, ..., floor(sqrt(N)) --> done using triangular numbers
- add single terms directly when freq(i) > floor(sqrt(N))
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    ll N;
    while (cin >> N) {
        ll S = sqrt(N), ans = 0;
        vector<ll> triangle(S + 1, 0);
        for (ll i = 1; i <= S; i++) triangle[i] = ((N / i) % MOD * ((N / i) % MOD + 1) / 2) % MOD;
        for (ll i = 1; i < S; i++) ans += (triangle[i] - triangle[i + 1]) * i;
        ans %= MOD;
        for (ll i = N / S; i >= 1; i--) ans += N / i * i;
        cout << ans % MOD << endl;
    }
 
    return 0;
}