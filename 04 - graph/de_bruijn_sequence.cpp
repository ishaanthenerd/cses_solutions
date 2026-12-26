#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
 
/*
SOLUTION

just run a DFS. it works and i have no idea why
*/

vector<int> ans;
vector<pii> adj;
vector<bool> visited;
 
bool dfs(int c) {
    if (ans.size() == visited.size()) {
        return true;
    }
    if (!visited[adj[c].first]) {
        visited[adj[c].first] = true;
        ans.push_back(adj[c].first);
        bool found = dfs(adj[c].first);
        if (found) return true;
        visited[adj[c].first] = false;
        ans.pop_back();
    }
    if (!visited[adj[c].second]) {
        visited[adj[c].second] = true;
        ans.push_back(adj[c].second);
        bool found = dfs(adj[c].second);
        if (found) return true;
        visited[adj[c].second] = false;
        ans.pop_back();
    }
    return false;
}
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int N;
    cin >> N;
    int M = 1 << N;
    adj.resize(M);
    visited.assign(M, false);
    for (int mask = 0; mask < M; mask++) {
        int check = mask << 1;
        if (check >= M) check -= M;
        adj[mask] = {check, check + 1};
    }
    visited[0] = true;
    ans.push_back(0);
    dfs(0);
    
    for (int i = 0; i < N; i++) cout << 0;
    for (int i = 1; i < M; i++) cout << ans[i] % 2;
    cout << endl;
 
    return 0;
}