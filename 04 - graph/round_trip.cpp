#include <bits/stdc++.h>
using namespace std;

/*
SOLUTION

build a dfs spanning tree
if there exists any back edge connecting b1 and b2, find their least common ancestor and go in a loop: 
lca -> ... -> b1 -> b2 -> ... -> lca
*/

vector<int> parent;
vector<vector<int>> adj;

void dfs(int c, int p = -1) {
    parent[c] = p;
    for (int d : adj[c]) {
        if (d == p || parent[d] != -2) continue;
        dfs(d, c);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    parent.assign(N, -2);
    adj.resize(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }

    for (int i = 0; i < N; i++) {
        if (parent[i] == -2) dfs(i);
    }

    int b1 = -1, b2 = -1;
    for (int i = 0; i < N; i++) {
        for (int j : adj[i]) {
            if (parent[j] == i || parent[i] == j) continue;
            b1 = i;
            b2 = j;
            break;
        }
    }

    if (b1 == -1) {
        cout << "IMPOSSIBLE" << endl;
        return 0;
    }

    vector<int> b1_path = {b1}, b2_path = {b2};
    while (parent[b1_path.back()] != -1) b1_path.push_back(parent[b1_path.back()]);
    while (parent[b2_path.back()] != -1) b2_path.push_back(parent[b2_path.back()]);
    reverse(b1_path.begin(), b1_path.end());
    reverse(b2_path.begin(), b2_path.end());

    int last = 0, min_sz = min(b1_path.size(), b2_path.size());
    while (last + 1 < min_sz && b1_path[last] == b2_path[last]) last++;

    vector<int> ans_path;
    for (int i = last; i < b1_path.size(); i++) ans_path.push_back(b1_path[i]);
    for (int i = b2_path.size() - 1; i >= last; i--) ans_path.push_back(b2_path[i]);
    cout << ans_path.size() << endl;
    for (int x : ans_path) cout << x + 1 << " ";
    cout << endl;

    return 0;
}