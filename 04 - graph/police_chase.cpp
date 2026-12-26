#include <bits/stdc++.h>
using namespace std;
using ll = long long;
 
/*
SOLUTION

max flow = min cut, so first do a max flow
to get the min cut, (1) find all nodes on the same side as the source (i.e. reachable by non-filled edges) and (2) extract all edges that connect nodes, one from the source side and one from the sink side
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
 
    ll N, M;
    cin >> N >> M;
    vector<vector<ll>> adj(N), capacity(N);
    for (ll i = 0; i < M; i++) {
        ll A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].push_back(B);
        adj[B].push_back(A);
        capacity[A].push_back(1);
        capacity[B].push_back(1);
    }
 
    Dinic d(adj, capacity);
    cout << d.max_flow(0, N - 1) << endl;
 
    vector<ll> visited(N, false);
    visited[0] = true;
    queue<ll> q;
    q.push(0);
    while (!q.empty()) {
        ll x = q.front();
        q.pop();
        for (ll y : d.edge_adj[x]) {
            if (!visited[d.edges[y].v] && d.edges[y].flow < d.edges[y].cap) {
                visited[d.edges[y].v] = true;
                q.push(d.edges[y].v);
            }
        }
    }
 
    set<pair<ll, ll>> found;
    for (Edge e : d.edges) {
        if (visited[e.u] && !visited[e.v] && e.flow == e.cap && found.find({e.u, e.v}) == found.end()) {
            cout << e.u + 1 << " " << e.v + 1 << endl;
            found.insert({e.u, e.v});
        }
    }
 
    return 0;
}