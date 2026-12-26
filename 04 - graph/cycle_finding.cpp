#include <bits/stdc++.h>
using namespace std;
using ll = long long;

/*
SOLUTION

implement Bellman-Ford; an update on the Nth time around means a negative cycle exists
keep track of the parent array as a single entity outside of the N relaxation loops; this allows previous steps to get preserved
to find the cycle, find any location that got updated at the end, go back N steps (guarantees backing into a cycle node), then go forward until the cycle has completed
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    map<int, map<int, ll>> edges;
    for (int i = 0; i < M; i++) {
        int A, B;
        ll C;
        cin >> A >> B >> C;
        A--;
        B--;
        if (edges.count(A) && edges[A].count(B)) edges[A][B] = min(edges[A][B], C);
        else edges[A][B] = C;
    }

    vector<ll> min_cost(N, 0);
    vector<int> parent(N, -1);
    int last_update = -1;
    for (int times = 0; times < N; times++) {
        if (times == N - 1) last_update = -1;
        for (auto x : edges) {
            int i = x.first;
            for (auto y : x.second) {
                int j = y.first;
                ll c = y.second;
                if (min_cost[i] + c < min_cost[j]) {
                    min_cost[j] = min_cost[i] + c;
                    parent[j] = i;
                    last_update = j;
                }
            }
        }
    }

    if (last_update == -1) {
        cout << "NO" << endl;
    }
    else {
        for (int i = 0; i < N; i++) last_update = parent[last_update];
        vector<int> cycle;
        for (int v = last_update;; v = parent[v]) {
            cycle.push_back(v);
            if (v == last_update && cycle.size() > 1) break;
        }
        reverse(cycle.begin(), cycle.end());
        cout << "YES" << endl;
        for (int i = 0; i < cycle.size(); i++) cout << cycle[i] + 1 << " \n"[i + 1 == cycle.size()];
    }

    return 0;
}