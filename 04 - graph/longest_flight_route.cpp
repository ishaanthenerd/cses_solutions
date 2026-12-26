#include <bits/stdc++.h>
using namespace std;

/*
SOLUTION

first, filter out any edges that can't be used from a path starting from node 1
then, run a topo sort on the remaining nodes --> use dp + keep track of previous to get the flight order
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].push_back(B);
    }

    vector<vector<int>> mod_adj(N);
    vector<bool> visited(N, false);
    visited[0] = true;
    queue<int> q;
    q.push(0);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (int y : adj[x]) {
            mod_adj[x].push_back(y);
            if (!visited[y]) {
                visited[y] = true;
                q.push(y);
            }
        }
    }
    if (!visited[N - 1]) {
        cout << "IMPOSSIBLE" << endl;
        return 0;
    }

    vector<int> topo_sort;
    vector<int> in_degree(N, 0);
    for (int i = 0; i < N; i++) for (int j : mod_adj[i]) in_degree[j]++;
    for (int i = 0; i < N; i++) if (in_degree[i] == 0 && visited[i]) q.push(i);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        topo_sort.push_back(x);
        for (int y : mod_adj[x]) {
            in_degree[y]--;
            if (in_degree[y] == 0) q.push(y);
        }
    }

    vector<int> dp(N, 0);
    vector<int> previous(N, -1);
    dp[0] = 1;
    for (int i = 0; i < topo_sort.size(); i++) {
        int x = topo_sort[i];
        for (int y : mod_adj[x]) {
            if (dp[y] < dp[x] + 1) {
                dp[y] = dp[x] + 1;
                previous[y] = x;
            }
        }
    }

    vector<int> ans = {N - 1};
    while (ans.back() != 0) ans.push_back(previous[ans.back()]);
    reverse(ans.begin(), ans.end());
    cout << ans.size() << endl;
    for (int i = 0; i < ans.size(); i++) cout << ans[i] + 1 << " \n"[i + 1 == ans.size()];

    return 0;
}