#include <bits/stdc++.h>
using namespace std;
using ll = long long;
 
/*
SOLUTION

implement Kruskal's algorithm
*/

struct DSU {
    vector<int> e;
    DSU(int N) : e(N, -1) {}
    int find(int x) {
        while (e[x] >= 0) x = e[x];
        return x;
    }
    void join(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return;
        if (e[x] > e[y]) swap(x, y);
        e[x] += e[y];
        e[y] = x;
    }
};
 
struct Edge {
    int A, B;
    ll C;
    Edge(int A, int B, ll C) : A(A), B(B), C(C) {}
    bool operator<(const Edge other) const { return C < other.C; }
};
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    vector<Edge> edges;
    for (int i = 0; i < M; i++) {
        int A, B;
        ll C;
        cin >> A >> B >> C;
        A--;
        B--;
        edges.push_back(Edge(A, B, C));
    }
    sort(edges.begin(), edges.end());
    
    DSU d(N);
    int added = 0;
    ll total_cost = 0;
    for (int i = 0; i < M; i++) {
        if (d.find(edges[i].A) == d.find(edges[i].B)) continue;
        d.join(edges[i].A, edges[i].B);
        added++;
        total_cost += edges[i].C;
    }
    
    if (added < N - 1) cout << "IMPOSSIBLE" << endl;
    else cout << total_cost << endl;
    
    return 0;
}