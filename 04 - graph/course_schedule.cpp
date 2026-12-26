#include <bits/stdc++.h>
using namespace std;

/*
SOLUTION

topo sort the classes and win
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].push_back(B);
    }

    vector<int> in_degree(N, 0), course_list;
    for (int i = 0; i < N; i++) for (int j : adj[i]) in_degree[j]++;
    queue<int> q;
    for (int i = 0; i < N; i++) if (in_degree[i] == 0) q.push(i);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        course_list.push_back(x);
        for (int y : adj[x]) {
            in_degree[y]--;
            if (in_degree[y] == 0) q.push(y);
        }
    }

    if (course_list.size() < N) cout << "IMPOSSIBLE" << endl;
    else for (int i = 0; i < N; i++) cout << course_list[i] + 1 << " \n"[i + 1 == N];

    return 0;
}