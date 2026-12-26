#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr ll MOD = 1e9 + 7;
 
/*
SOLUTION

use binary exponentiation and win
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int N;
    cin >> N;
    while (N--) {
        ll A, B;
        cin >> A >> B;
        A %= MOD;
        ll ans = 1, temp = A;
        while (B) {
            if (B & 1) ans = (ans * temp) % MOD;
            temp = (temp * temp) % MOD;
            B >>= 1;
        }
        cout << ans << endl;
    }
 
    return 0;
}