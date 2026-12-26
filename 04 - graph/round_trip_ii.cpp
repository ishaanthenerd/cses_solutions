#include <bits/stdc++.h>
using namespace std;

/*
SOLUTION

to detect a cycle in a directed graph, use a three-color approach (unvisited, exploring, dead)
at the start of calling dfs, change unvisited -> exploring; once it's done, change exploring -> dead
if going from an exploring node to another exploring node, we're done (prior = child node, go up w/ parent)
*/

int top, bottom;
vector<int> visited, parent;
vector<vector<int>> adj;

bool dfs(int c) {
    visited[c] = 1; // = exploring
    for (int d : adj[c]) {
        if (visited[d] == 0) {
            parent[d] = c;
            if (dfs(d)) return true;
        }
        if (visited[d] == 1) {
            top = d;
            bottom = c;
            return true;
        }
    }
    visited[c] = 2; // = dead
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    visited.assign(N, 0); // = unvisted
    parent.assign(N, -1);
    adj.resize(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].push_back(B);
    }
    
    top = bottom = -1;
    for (int i = 0; i < N; i++) {
        if (visited[i] == 0) {
            bool detected = dfs(i);
            if (detected) break;
        }
    }

    if (top == -1) {
        cout << "IMPOSSIBLE" << endl;
    }
    else {
        vector<int> ans = {bottom};
        while (ans.back() != top) ans.push_back(parent[ans.back()]);
        ans.push_back(bottom);
        reverse(ans.begin(), ans.end());
        cout << ans.size() << endl;
        for (int i = 0; i < ans.size(); i++) cout << ans[i] + 1 << " \n"[i + 1 == ans.size()];
    }

    return 0;
}