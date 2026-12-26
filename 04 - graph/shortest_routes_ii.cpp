#include <bits/stdc++.h>
using namespace std;
using ll = long long;
 
/*
SOLUTION

implement Floyd-Warshall and win
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M, Q;
    cin >> N >> M >> Q;
    vector<vector<ll>> dp(N, vector<ll>(N, LLONG_MAX));
    for (int i = 0; i < M; i++) {
        int A, B;
        ll C;
        cin >> A >> B >> C;
        A--;
        B--;
        dp[A][B] = min(dp[A][B], C);
        dp[B][A] = min(dp[B][A], C);
    }
    
    for (int i = 0; i < N; i++) dp[i][i] = 0;
    for (int k = 0; k < N; k++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if (dp[i][k] == LLONG_MAX || dp[k][j] == LLONG_MAX) continue;
                dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j]);
            }
        }
    }
    
    while (Q--) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        cout << (dp[A][B] == LLONG_MAX ? -1 : dp[A][B]) << endl;
    }
    
    return 0;
}