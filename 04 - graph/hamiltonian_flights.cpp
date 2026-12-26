#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using ll = long long;
constexpr ll MOD = 1e9 + 7;
 
/*
SOLUTION

use dp where dp[mask][final] = # of ways to access all of the cities turned on in mask with final at the end
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int N, M;
    cin >> N >> M;
    int adj[N][N];
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) adj[i][j] = 0;
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A][B]++;
    }
 
    ll dp[1LL << N][N];
    for (int i = 0; i < (1LL << N); i++) for (int j = 0; j < N; j++) dp[i][j] = 0;
    dp[1][0] = 1;
    for (int mask = 1; mask < (1LL << N); mask += 2) {
        for (int start = 0; start < N; start++) {
            if (dp[mask][start] == 0) continue;
            if ((mask & (1LL << start)) == 0) continue;
            for (int end = 0; end < N; end++) {
                if ((mask & (1LL << end)) > 0) continue;
                if (adj[start][end] == 0) continue;
                dp[mask ^ (1LL << end)][end] = (dp[mask ^ (1LL << end)][end] + dp[mask][start] * adj[start][end]) % MOD;
            }
        }
    }
    cout << dp[(1LL << N) - 1][N - 1] << endl;
 
    return 0;
}