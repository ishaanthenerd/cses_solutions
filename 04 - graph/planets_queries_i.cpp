#include <bits/stdc++.h>
using namespace std;

/*
SOLUTION

use a sparse table to store lifts of size 2^i, then rewrite K as its binary representation & apply lifts as needed
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;
    vector<vector<int>> st(30, vector<int>(N + 1, 0));
    for (int i = 1; i <= N; i++) cin >> st[0][i];
    for (int lvl = 1; lvl < 30; lvl++) {
        for (int i = 1; i <= N; i++) {
            st[lvl][i] = st[lvl - 1][st[lvl - 1][i]];
        }
    }

    while (Q--) {
        int X, K;
        cin >> X >> K;
        for (int i = 0; i < 30; i++) if (K & (1 << i)) X = st[i][X];
        cout << X << endl;
    }

    return 0;
}