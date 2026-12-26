#include <bits/stdc++.h>
using namespace std;
 
/*
SOLUTION

find a Eulerian circuit starting from node 1
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int N, M;
    cin >> N >> M;
    vector<set<int>> adj(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].insert(B);
        adj[B].insert(A);
    }
 
    for (int i = 0; i < N; i++) if (adj[i].size() % 2 == 1) {
        cout << "IMPOSSIBLE" << endl;
        return 0;
    }
 
    vector<bool> visited(N, false);
    visited[0] = true;
    queue<int> q;
    q.push(0);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (int y : adj[x]) {
            if (!visited[y]) {
                visited[y] = true;
                q.push(y);
            }
        }
    }
    for (int i = 0; i < N; i++) if (!visited[i] && adj[i].size() != 0) {
        cout << "IMPOSSIBLE" << endl;
        return 0;
    }
 
    stack<int> st;
    st.push(0);
    vector<int> ans;
    while (!st.empty()) {
        int x = st.top();
        if (adj[x].size() == 0) {
            ans.push_back(x);
            st.pop();
        }
        else {
            int y = *adj[x].begin();
            adj[x].erase(y);
            adj[y].erase(x);
            st.push(y);
        }
    }
    for (int i = 0; i < ans.size(); i++) cout << ans[i] + 1 << " \n"[i + 1 == ans.size()];
 
    return 0;
}