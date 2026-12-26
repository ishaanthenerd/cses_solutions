#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr ll MOD = 1e9 + 7;
 
/*
SOLUTION

first compute B^C modulo (MOD - 1) = sub (Fermat's Little Thm), then compute A^sub modulo (MOD) to win
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int N;
    cin >> N;
    while (N--) {
        ll A, B, C;
        cin >> A >> B >> C;

        B %= (MOD - 1);
        ll sub = 1, sub_temp = B;
        while (C) {
            if (C & 1) sub = (sub * sub_temp) % (MOD - 1);
            sub_temp = (sub_temp * sub_temp) % (MOD - 1);
            C >>= 1;
        }

        A %= MOD;
        ll ans = 1, temp = A;
        while (sub) {
            if (sub & 1) ans = (ans * temp) % MOD;
            temp = (temp * temp) % MOD;
            sub >>= 1;
        }
        cout << ans << endl;
    }
 
    return 0;
}