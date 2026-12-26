#include <bits/stdc++.h>
using namespace std;
 
/*
SOLUTION

find a Eulerian path by (1) inserting the N - 1 --> 0 edge, (2) getting the cycle, and (3) removing the extra edge
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int N, M;
    cin >> N >> M;
    vector<multiset<int>> adj(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].insert(B);
    }
    adj[N - 1].insert(0);
 
    vector<int> in_degree(N, 0);
    for (int i = 0; i < N; i++) for (int j : adj[i]) in_degree[j]++;
    for (int i = 0; i < N; i++) if (adj[i].size() != in_degree[i]) {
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
 
    vector<int> ans;
    stack<int> st;
    st.push(0);
    while (!st.empty()) {
        int x = st.top();
        if (adj[x].size() == 0) {
            ans.push_back(x);
            st.pop();
        }
        else {
            int y = *adj[x].begin();
            adj[x].erase(y);
            st.push(y);
        }
    }
    reverse(ans.begin(), ans.end());
    if (ans.back() == 0) ans.pop_back();
 
    if (!(ans[0] == 0 && ans.back() == N - 1)) {
        int first_idx = 0;
        while (!(ans[first_idx] == N - 1 && ans[first_idx + 1] == 0)) first_idx++;
        first_idx = (first_idx + 1) % ans.size();
        vector<int> modified;
        for (int i = first_idx; modified.size() < ans.size(); i = (i + 1) % ans.size()) {
            modified.push_back(ans[i]);
        } 
        ans = modified;
    }
    for (int i = 0; i < ans.size(); i++) cout << ans[i] + 1 << " \n"[i + 1 == ans.size()];
 
    return 0;
}