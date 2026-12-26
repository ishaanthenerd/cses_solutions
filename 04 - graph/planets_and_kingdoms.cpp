#include <bits/stdc++.h>
using namespace std;
 
/*
SOLUTION

find all of the strongly connected components
*/

int cur_time;
vector<vector<int>> adj, rev;
vector<bool> visited;
vector<int> time_out;
vector<int> cc; // -1 = unvisited, 0 = exploring, >0 = dead
vector<int> explored;
 
void dfs(int c, bool is_rev) {
    if (is_rev) {
        for (int d : rev[c]) {
            if (cc[d] == -1) {
                cc[d] = 0;
                explored.push_back(d);
                dfs(d, true);
            }
        }
    }
    else {
        for (int d : adj[c]) {
            if (!visited[d]) {
                visited[d] = true;
                dfs(d, false);
            }
        }
        time_out[c] = cur_time++;
    }
}
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    adj.resize(N);
    rev.resize(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].push_back(B);
        rev[B].push_back(A);
    }
    
    cur_time = 0;
    time_out.assign(N, -1);
    visited.assign(N, false);
    for (int i = 0; i < N; i++) if (time_out[i] == -1) {
        visited[i] = true;
        dfs(i, false);
    }
    vector<int> order(N);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](const int a, const int b) { return time_out[a] > time_out[b]; });
    
    int component_num = 1;
    cc.assign(N, -1);
    for (int i : order) {
        if (cc[i] == -1) {
            cc[i] = 0;
            explored.push_back(i);
            dfs(i, true);
            for (int x : explored) cc[x] = component_num;
            component_num++;
        }
        explored.clear();
    }
    cout << component_num - 1 << endl;
    for (int i = 0; i < N; i++) cout << cc[i] << " \n"[i + 1 == N];
    
    return 0;