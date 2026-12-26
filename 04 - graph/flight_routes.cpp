#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;

/*
SOLUTION

since K is small, store the K best costs at each node (max heap); keep a separate min heap for general updates
push if (1) < K costs exist or (2) the route provides an improvement over the destination's current worst
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M, K;
    cin >> N >> M >> K;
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

    vector<priority_queue<ll>> best_cost(N); // Kth best cost (top) to best cost for each node
    best_cost[0].push(0);
    auto cmp = [&](const pll a, const pll b) { return a.second > b.second; };
    priority_queue<pll, vector<pll>, decltype(cmp)> pq(cmp); // stores unprocessed stuff
    pq.push({0, 0});

    while (!pq.empty()) {
        pll p = pq.top();
        pq.pop();
        int i = p.first;
        ll cur_c = p.second;
        for (int j_idx = 0; j_idx < adj[i].size(); j_idx++) {
            int j = adj[i][j_idx];
            ll edge_c = cost[i][j_idx];
            if (best_cost[j].size() < K || cur_c + edge_c < best_cost[j].top()) {
                best_cost[j].push(cur_c + edge_c);
                if (best_cost[j].size() > K) best_cost[j].pop();
                pq.push({j, cur_c + edge_c});
            }
        }
    }

    vector<ll> ans;
    while (!best_cost[N - 1].empty()) {
        ans.push_back(best_cost[N - 1].top());
        best_cost[N - 1].pop();
    }
    reverse(ans.begin(), ans.end());
    for (int i = 0; i < K; i++) cout << ans[i] << " \n"[i + 1 == K];

    return 0;
}