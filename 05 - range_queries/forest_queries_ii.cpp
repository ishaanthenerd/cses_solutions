#include <bits/stdc++.h>
using namespace std;

/*
SOLUTION

use 2D fenwick tree and win
*/

// 0-indexed
template <typename T>
struct Fenwick2D {
    int n, m;
    vector<vector<T>> bit;
    Fenwick2D(vector<vector<T>> init) : n(init.size()), m(init[0].size()) {
        bit.assign(n, vector<T>(m, 0));
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) add(i, j, init[i][j]);
    }

    void add(int x, int y, T del) {
        for (int i = x; i < n; i = (i | (i + 1))) {
            for (int j = y; j < n; j = (j | (j + 1))) {
                bit[i][j] += del;
            }
        }
    }

    // use 2D prefix sum trick
    T sum(int x, int y) {
        T ans = 0;
        for (int i = x; i >= 0; i = (i & (i + 1)) - 1) {
            for (int j = y; j >= 0; j = (j & (j + 1)) - 1) {
                ans += bit[i][j];
            }
        }
        return ans;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, Q;
    cin >> N >> Q;
    vector<string> arr(N);
    for (int i = 0; i < N; i++) cin >> arr[i];

    vector<vector<int>> has_tree(N, vector<int>(N, 0));
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) has_tree[i][j] = (arr[i][j] == '*');
    Fenwick2D<int> ft(has_tree);

    while (Q--) {
        int tp;
        cin >> tp;
        if (tp == 1) {
            int x, y;
            cin >> x >> y;
            x--;
            y--;
            ft.add(x, y, (has_tree[x][y] == 1 ? -1 : 1));
            has_tree[x][y] ^= 1;
        }
        else {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            x1--;
            y1--;
            x2--;
            y2--;
            cout << ft.sum(x2, y2) - ft.sum(x1 - 1, y2) - ft.sum(x2, y1 - 1) + ft.sum(x1 - 1, y1 - 1) << endl;
        }
    }

    return 0;
}