#include <bits/stdc++.h>
using namespace std;
using ll = long long;
 
/*
SOLUTION

flip the problem; multiply all scores by -1 and try to get the lowest score
if Bellman-Ford detects a new problematic update, check if it propagates to the end
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N);
    vector<vector<ll>> cost(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        ll C;
        cin >> A >> B >> C;
        A--;
        B--;
        C *= -1;
        adj[A].push_back(B);
        cost[A].push_back(C);
    }
    
    vector<ll> lowest(N, LLONG_MAX);
    lowest[0] = 0;
    for (int times = 1; times < N; times++) {
        for (int i = 0; i < N; i++) {
            if (lowest[i] == LLONG_MAX) continue;
            for (int j_idx = 0; j_idx < adj[i].size(); j_idx++) {
                int j = adj[i][j_idx];
                ll c = cost[i][j_idx];
                if (lowest[i] + c < lowest[j]) {
                    lowest[j] = lowest[i] + c;
                }
            }
        }
    }
    
    vector<int> update_possible;
    for (int i = 0; i < N; i++) {
        if (lowest[i] == LLONG_MAX) continue;
        for (int j_idx = 0; j_idx < adj[i].size(); j_idx++) {
            int j = adj[i][j_idx];
            ll c = cost[i][j_idx];
            if (lowest[i] + c < lowest[j]) {
                update_possible.push_back(j);
                break;
            }
        }
    }
    
    vector<bool> visited(N, false);
    queue<int> q;
    for (int x : update_possible) {
        visited[x] = true;
        q.push(x);
    }
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (int y : adj[x]) {
            if (!visited[y]) {
                visited[y] = true;
                q.push(y);
            }
        }
    }
    
    if (visited[N - 1]) cout << -1 << endl;
    else cout << -lowest[N - 1] << endl;
    
    return 0;
}