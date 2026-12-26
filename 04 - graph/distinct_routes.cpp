#include <bits/stdc++.h>
using namespace std;
using ll = long long;
 
/*
SOLUTION

the number of distinct routes equals the max flow, so implement Dinic's
to get the paths, filter for valid edges (filled flow, correct ordering of u/v) in a new adjacency list and construct paths by picking edges from that adjacency list (specific choices don't matter here)
*/

struct Edge {
    ll u, v, flow, cap;
    Edge(ll u, ll v, ll flow, ll cap) : u(u), v(v), flow(flow), cap(cap) {}
};
 
struct Dinic {
    ll n, source, sink;
    queue<ll> q;
    vector<ll> level;
    vector<vector<ll>> edge_adj;
    vector<Edge> edges;
 
    Dinic(vector<vector<ll>> adj, vector<vector<ll>> capacity) : n(adj.size()), level(n, -1), edge_adj(n) {
        for (ll i = 0; i < n; i++) {
            for (ll j_idx = 0; j_idx < adj[i].size(); j_idx++) {
                ll j = adj[i][j_idx], c = capacity[i][j_idx];
                edge_adj[i].push_back(edges.size());
                edge_adj[j].push_back(edges.size() + 1);
                edges.push_back(Edge(i, j, 0, c));
                edges.push_back(Edge(j, i, c, c));
            }
        }
    }
 
    bool bfs(ll node) {
        level[node] = 0;
        q.push(node);
        while (!q.empty()) {
            ll x = q.front();
            q.pop();
            for (ll idx : edge_adj[x]) {
                if (level[edges[idx].v] == -1 && edges[idx].cap > edges[idx].flow) {
                    level[edges[idx].v] = level[x] + 1;
                    q.push(edges[idx].v);
                }
            }
        }
        return level[sink] != -1;
    }
 
    ll dfs(ll node, ll cur_flow = LLONG_MAX) {
        if (node == sink) return cur_flow;
        for (ll idx : edge_adj[node]) {
            if (level[edges[idx].v] == level[node] + 1 && edges[idx].cap > edges[idx].flow) {
                ll new_flow = min(cur_flow, edges[idx].cap - edges[idx].flow);
                ll added = dfs(edges[idx].v, new_flow);
                if (added > 0) {
                    edges[idx].flow += added;
                    edges[idx ^ 1].flow -= added;
                    return added;
                }
                else level[edges[idx].v] = -1;
            }
        }
        return 0;
    }
 
    ll max_flow(ll source, ll sink) {
        this->source = source;
        this->sink = sink;
        ll ans = 0;
        while (true) {
            level.assign(n, -1);
            if (!bfs(source)) break;
            ans += dfs(source);
        }
        return ans;
    }
};
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int N, M;
    cin >> N >> M;
    vector<vector<ll>> adj(N), cost(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].push_back(B);
        cost[A].push_back(1);
    }
 
    Dinic d(adj, cost);
    cout << d.max_flow(0, N - 1) << endl;
 
    int total_edges = 0;
    vector<set<int>> modified_adj(N);
    for (int i = 0; i < N; i++) {
        for (int e : d.edge_adj[i]) {
            if (e % 2 == 1) continue;
            if (d.edges[e].flow == d.edges[e].cap) {
                modified_adj[d.edges[e].u].insert(d.edges[e].v);
                total_edges++;
            }
        }
    }
 
    while (total_edges > 0) {
        vector<int> ans;
        ans.push_back(0);
        while (ans.back() != N - 1) {
            int follow = *modified_adj[ans.back()].begin();
            modified_adj[ans.back()].erase(follow);
            total_edges--;
            ans.push_back(follow);
        }
        cout << ans.size() << endl;
        for (int i = 0; i < ans.size(); i++) cout << ans[i] + 1 << " \n"[i + 1 == ans.size()];
    }
 
    return 0;
}