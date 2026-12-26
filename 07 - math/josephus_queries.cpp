#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr ll MOD = 1e9 + 7;
 
/*
SOLUTION

use the normal Josephus answer (A) to collapse the problem down into a case where N is a power of two
perform rounds of deletion as specified; if the computed index is > N, convert it back down to < A
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    ll Q;
    cin >> Q;
    while (Q--) {
        ll N, K;
        cin >> N >> K;
        if (2 * K <= N) {
            cout << 2 * K << endl;
            continue;
        }

        ll start = 30;
        while ((N & (1LL << start)) == 0) start--;
        ll A = ((N ^ (1LL << start)) << 1) + 1; // normal Josephus answer
        if (K == N) {
            cout << A << endl;
            continue;
        }
        K -= A / 2; // remove people who already got killed

        /*
        idea: perform rounds of deletion until done
        people left are {A, A + 1, ..., N} + {1, 3, ..., A - 2}
        if beyond N, double and subtract 2N + 1
        go every 2nd, then every 3 mod 4, then every 5 mod 8, ...
        */

        ll power_of_two = start - 1;
        ll first_killed = 2;
        while (true) {
            ll purge = (1LL << power_of_two);
            if (K <= purge) {
                ll skip = (1LL << (start - power_of_two));
                ll last = A - 1 + first_killed + (K - 1) * skip;
                if (last > N) last = 2 * last - (2 * N + 1);
                cout << last << endl;
                break;
            }
            else {
                K -= purge;
                power_of_two--;
                first_killed = (first_killed << 1) - 1;
            }
        }
    }
 
    return 0;
}