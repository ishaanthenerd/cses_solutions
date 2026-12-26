#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
 
/*
SOLUTION

make two sets of nodes (one for before using the coupon, one for after)
make three sets of edges (original set in before, original set in before, half-edges in the cross)
run Dijkstra's to win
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
        if (edges.count(B) && edges[A].count(B + N)) edges[A][B + N] = min(edges[A][B + N], C / 2);
        else edges[A][B + N] = C / 2;
        if (edges.count(A + N) && edges[A + N].count(B + N)) edges[A + N][B + N] = min(edges[A + N][B + N], C);
        else edges[A + N][B + N] = C;
    }
    
    vector<bool> fixed(2 * N, false);
    vector<int> previous(2 * N, -1);
    vector<ll> cheapest(2 * N, LLONG_MAX);
    cheapest[0] = 0;
    
    auto cmp = [&](pll x, pll y) { return x.second > y.second; };
    priority_queue<pll, vector<pll>, decltype(cmp)> pq(cmp);
    pq.push({0, 0});
    
    while (!pq.empty()) {
        pll p = pq.top();
        pq.pop();
        int x = p.first;
        if (fixed[x]) continue;
        fixed[x] = true;
        for (auto i : edges[x]) {
            int y = i.first;
            ll c = i.second;
            if (!fixed[y] && cheapest[x] + c < cheapest[y]) {
                cheapest[y] = cheapest[x] + c;
                previous[y] = x;
                pq.push({y, cheapest[y]});
            }
        }
    }
    cout << min(cheapest[N - 1], cheapest[2 * N - 1]) << endl;
    
    return 0;
}