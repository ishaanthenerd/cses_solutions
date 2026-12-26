#include <bits/stdc++.h>
using namespace std;
using ll = long long;
 
/*
SOLUTION

divide the nodes into strongly connected components; make their component topo graph too
implement DP on components; for each component in topo order, pick the best prior and add this component's total number of reachable coins 
*/

int cur_time, cur_comp;
vector<int> time_out, comp;
vector<vector<int>> adj, rev, comp_adj, comp_rev;
 
void dfs(int c, bool is_rev) {
    if (is_rev) {
        comp[c] = cur_comp;
        for (int d : rev[c]) {
            if (comp[d] == -1) dfs(d, true);
        }
    }
    else {
        time_out[c] = 0;
        for (int d : adj[c]) {
            if (time_out[d] == -1) dfs(d, false);
        }
        time_out[c] = cur_time++;
    }
}
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int N, M;
    cin >> N >> M;
    vector<ll> score(N);
    for (int i = 0; i < N; i++) cin >> score[i];
    adj.resize(N);
    rev.resize(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].push_back(B);
        rev[B].push_back(A);
    }
 
    cur_time = 1;
    time_out.assign(N, -1);
    for (int i = 0; i < N; i++) if (time_out[i] == -1) dfs(i, false);
    
    vector<int> order(N);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](const int a, const int b) { return time_out[a] > time_out[b]; });
    cur_comp = 0;
    comp.assign(N, -1);
    for (int i : order) if (comp[i] == -1) {
        dfs(i, true);
        cur_comp++;
    }
 
    comp_adj.resize(cur_comp);
    for (int i = 0; i < N; i++) for (int j : adj[i]) if (comp[i] != comp[j]) comp_adj[comp[i]].push_back(comp[j]);
    vector<int> in_degree(cur_comp, 0);
    for (int i = 0; i < cur_comp; i++) for (int j : comp_adj[i]) in_degree[j]++;
    vector<int> comp_order;
    queue<int> q;
    for (int i = 0; i < cur_comp; i++) if (in_degree[i] == 0) q.push(i);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        comp_order.push_back(x);
        for (int y : comp_adj[x]) {
            in_degree[y]--;
            if (in_degree[y] == 0) q.push(y);
        }
    }
 
    comp_rev.resize(cur_comp);
    for (int i = 0; i < cur_comp; i++) for (int j : comp_adj[i]) comp_rev[j].push_back(i);
    vector<ll> comp_score(cur_comp, 0);
    for (int i = 0; i < N; i++) {
        comp_score[comp[i]] += score[i];
    }
    for (int i : comp_order) {
        ll best_prev = 0;
        for (int j : comp_rev[i]) best_prev = max(best_prev, comp_score[j]);
        comp_score[i] += best_prev;
    }
    ll ans = 0;
    for (ll l : comp_score) ans = max(ans, l);
    cout << ans << endl;
 
    return 0;
}