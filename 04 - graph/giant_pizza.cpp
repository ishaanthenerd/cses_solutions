#include <bits/stdc++.h>
using namespace std;
 
/*
SOLUTION

implement 2SAT by (1) finding the strongly connected components, (2) creating the SCC graph and topo ordering, and (3) checking if x --> ~x or if ~x --> x
note that if both hold, then no choice of pizza toppings works; if just one does, there's a choice for x
*/

int cur_time, cur_component;
vector<int> time_out, component;
vector<vector<int>> adj, rev, comp_adj;
 
void dfs(int c) {
    time_out[c] = 0;
    for (int d : adj[c]) {
        if (time_out[d] == -1) {
            dfs(d);
        }
    }
    time_out[c] = cur_time++;
}
 
void rev_dfs(int c) {
    component[c] = cur_component;
    for (int d : rev[c]) {
        if (component[d] == -1) {
            rev_dfs(d);
        }
    }
}
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int N, M;
    cin >> N >> M;
    adj.resize(2 * M); // false (M) + truth (M)
    for (int i = 0; i < N; i++) {
        char A, B;
        int X, Y;
        cin >> A >> X >> B >> Y;
        X--;
        Y--;
        if (A == '+') X += M;
        if (B == '+') Y += M;
        adj[X >= M ? X - M : X + M].push_back(Y);
        adj[Y >= M ? Y - M : Y + M].push_back(X);
    }
 
    cur_time = 1;
    time_out.assign(2 * M, -1);
    for (int i = 0; i < 2 * M; i++) if (time_out[i] == -1) dfs(i);
 
    vector<int> order(2 * M);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](const int a, const int b) { return time_out[a] > time_out[b]; });
    rev.resize(2 * M);
    for (int i = 0; i < 2 * M; i++) for (int j : adj[i]) rev[j].push_back(i);
 
    cur_component = 0;
    component.assign(2 * M, -1);
    for (int i : order) if (component[i] == -1) {
        rev_dfs(i);
        cur_component++;
    }
 
    comp_adj.resize(cur_component);
    for (int i = 0; i < 2 * M; i++) {
        for (int j : adj[i]) {
            if (component[i] != component[j]) {
                comp_adj[component[i]].push_back(component[j]);
            }
        }
    }
 
    vector<int> component_order;
    vector<int> in_degree(cur_component, 0);
    for (int i = 0; i < cur_component; i++) for (int j : comp_adj[i]) in_degree[j]++;
    queue<int> q;
    for (int i = 0; i < cur_component; i++) if (in_degree[i] == 0) q.push(i);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        component_order.push_back(x);
        for (int y : comp_adj[x]) {
            in_degree[y]--;
            if (in_degree[y] == 0) q.push(y);
        }
    }
    vector<int> component_to_position(cur_component);
    for (int i = 0; i < cur_component; i++) component_to_position[component_order[i]] = i;
 
    bool contradiction = false;
    vector<bool> ans(M);
    for (int i = 0; i < M; i++) {
        if (component_to_position[component[i]] < component_to_position[component[i + M]]) {
            ans[i] = true;
        }
        else if (component_to_position[component[i]] > component_to_position[component[i + M]]) {
            ans[i] = false;
        }
        else {
            contradiction = true;
            break;
        }
    }
 
    if (contradiction) cout << "IMPOSSIBLE" << endl;
    else for (int i = 0; i < M; i++) cout << (ans[i] ? '+' : '-') << " \n"[i + 1 == M];
 
    return 0;
}