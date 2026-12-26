#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pll = pair<ll, ll>;
constexpr ll MOD = 1e9 + 7;
constexpr ll INF = 1e16;

/*
SOLUTION

this problem is Dijkstra's but more annoying
if new_cost < cur_cost, replace everything that the destination node has with that of the source node
if new_cost = cur_cost, combine everything between the source node and destination node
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

    vector<bool> fixed(N, false);
    vector<ll> min_price(N, INF);
    vector<ll> min_count(N, 0);
    vector<int> min_flights(N, MOD);
    vector<int> max_flights(N, -MOD);
    min_price[0] = 0;
    min_count[0] = 1;
    min_flights[0] = 0;
    max_flights[0] = 0;

    auto cmp = [&](const pll a, const pll b) { return a.second > b.second; };
    priority_queue<pll, vector<pll>, decltype(cmp)> pq(cmp);
    pq.push({0, 0});

    while (!pq.empty()) {
        pll p = pq.top();
        pq.pop();
        int x = p.first;
        if (fixed[x]) continue;
        fixed[x] = true;
        ll cur_c = p.second;

        for (int i = 0; i < adj[x].size(); i++) {
            int y = adj[x][i];
            if (fixed[y]) continue;
            ll edge_c = cost[x][i];

            if (cur_c + edge_c < min_price[y]) {
                min_price[y] = cur_c + edge_c;
                min_count[y] = min_count[x];
                min_flights[y] = min_flights[x] + 1;
                max_flights[y] = max_flights[x] + 1;
                pq.push({y, min_price[y]});
            }
            else if (cur_c + edge_c == min_price[y]) {
                min_count[y] = (min_count[y] + min_count[x]) % MOD;
                min_flights[y] = min(min_flights[y], min_flights[x] + 1);
                max_flights[y] = max(max_flights[y], max_flights[x] + 1);
                pq.push({y, min_price[y]});
            }
        }
    }

    cout << min_price[N - 1] << " " << min_count[N - 1] << " " << min_flights[N - 1] << " " << max_flights[N - 1] << endl;

    return 0;
}