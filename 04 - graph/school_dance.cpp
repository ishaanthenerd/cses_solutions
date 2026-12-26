#include <bits/stdc++.h>
using namespace std;
using ll = long long;
 
/*
SOLUTION

bipartite matching is a max flow problem, so implement Dinic's
to get the matching, for each node on the left, check its edges to the right for the one that is filled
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
 
    int N, M, K;
    cin >> N >> M >> K;
    vector<vector<ll>> adj(N + M + 2), cost(N + M + 2);
    for (int i = 1; i <= N; i++) {
        adj[0].push_back(i);
        cost[0].push_back(1);
    }
    for (int i = 0; i < K; i++) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(N + B);
        cost[A].push_back(1);
    }
    for (int i = N + 1; i <= N + M; i++) {
        adj[i].push_back(N + M + 1);
        cost[i].push_back(1);
    }
 
    Dinic d(adj, cost);
    cout << d.max_flow(0, N + M + 1) << endl;
    for (int i = 1; i <= N; i++) {
        for (int e : d.edge_adj[i]) {
            if (d.edges[e].flow == d.edges[e].cap && d.edges[e].u < d.edges[e].v) {
                cout << d.edges[e].u << " " << d.edges[e].v - N << endl;
            }
        }
    }
 
    return 0;
}