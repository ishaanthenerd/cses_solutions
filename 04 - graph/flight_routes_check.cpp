#include <bits/stdc++.h>
using namespace std;

/*
SOLUTION

it suffices to check if every node can go to and come from node 1
*/
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    vector<vector<int>> adj(N), rev(N);
    for (int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        adj[A].push_back(B);
        rev[B].push_back(A);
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
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            cout << "NO" << endl;
            cout << 1 << " " << i + 1 << endl;
            return 0;
        }
    }
    
    visited.assign(N, false);
    visited[0] = true;
    q.push(0);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (int y : rev[x]) {
            if (!visited[y]) {
                visited[y] = true;
                q.push(y);
            }
        }
    }
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            cout << "NO" << endl;
            cout << i + 1 << " " << 1 << endl;
            return 0;
        }
    }
    
    cout << "YES" << endl;
    
    return 0;
}