#include <bits/stdc++.h>
using namespace std;
 
/*
SOLUTION

just recurse through with DFS, storing visited nodes to stop any node from rerunning its cycle
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    cin >> N;
    vector<int> next_node(N);
    for (int i = 0; i < N; i++) {
        cin >> next_node[i];
        next_node[i]--;
    }
 
    vector<int> visited(N, 0);
    vector<int> ans(N);
    set<int> exploring_set;
    
    for (int i = 0; i < N; i++) if (visited[i] == 0) {
        vector<int> st = {i};
        visited[i] = 1;
        exploring_set.insert(i);
        
        while (true) {
            int candidate = next_node[st.back()];
            st.push_back(candidate);
            if (visited[candidate] == 1 || visited[candidate] == 2) break;
            visited[candidate] = 1;
            exploring_set.insert(candidate);
        }
        
        if (visited[st.back()] == 1) {
            int critical_idx = st.size() - 1;
            do { critical_idx--; } while (st[critical_idx] != st.back());
            for (int i = st.size() - 2; i >= critical_idx; i--) ans[st[i]] = st.size() - 1 - critical_idx;
            for (int i = critical_idx - 1; i >= 0; i--) ans[st[i]] = ans[st[i + 1]] + 1;
        }
        else {
            for (int i = st.size() - 2; i >= 0; i--) ans[st[i]] = ans[st[i + 1]] + 1;
        }
        
        for (int x : exploring_set) visited[x] = 2;
        exploring_set.clear();
    }
    
    for (int i = 0; i < N; i++) cout << ans[i] << " \n"[i + 1 == N];
    
    return 0;
}