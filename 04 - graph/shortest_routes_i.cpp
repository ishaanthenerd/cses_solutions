#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
 
/*
SOLUTION

implement Dijkstra's algorithm and win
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
        adj[A].push_back(B);
        cost[A].push_back(C);
    }
    
    vector<ll> cheapest(N, LLONG_MAX);
    cheapest[0] = 0;
    vector<bool> fixed(N, false);
    
    auto cmp = [&](const pll x, const pll y) { return x.second > y.second; };
    priority_queue<pll, vector<pll>, decltype(cmp)> pq(cmp);
    pq.push({0, 0});
    while (!pq.empty()) {
        pll p = pq.top();
        pq.pop();
        int x = p.first;
        if (fixed[x]) continue;
        fixed[x] = true;
        for (int i = 0; i < adj[x].size(); i++) {
            int y = adj[x][i];
            ll c = cost[x][i];
            if (!fixed[y] && p.second + c < cheapest[y]) {
                cheapest[y] = p.second + c;
                pq.push({y, cheapest[y]});
            }
        }
    }
    
    for (int i = 0; i < N; i++) cout << cheapest[i] << " \n"[i + 1 == N];
    
    return 0;
}