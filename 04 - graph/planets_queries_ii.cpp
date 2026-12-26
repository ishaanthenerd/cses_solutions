#include <bits/stdc++.h>
using namespace std;
 
/*
SOLUTION

just read this monstrosity. it's so long...
*/

vector<int> next_node; // the following node
vector<int> visited; // 0 = unvisited, 1 = exploring, 2 = dead
 
set<int> exploring_set; // keeps track of current exploring nodes
vector<int> head; // first following node (including self) that is part of a loop
vector<int> steps; // number of steps to get to this node's head
vector<int> loop_num; // which loop this node's head is a part of
vector<int> loop_size; // the size of each loop
vector<int> loop_pos; // which position in the loop this node is on (if equal to head)
 
int cur_time;
vector<set<int>> adj; // for each node, generate all nodes leading into it (minus the one directly in its loop, if any)
vector<int> walk_in; // stores the in time for the Euler walk
vector<int> walk_out; // stores the out time for the Euler walk
 
void walk(int x) {
    walk_in[x] = cur_time++;
    for (int y : adj[x]) walk(y);
    walk_out[x] = cur_time++;
}
 
bool is_descendant(int a, int b) {
    return walk_in[b] <= walk_in[a] && walk_out[a] <= walk_out[b];
}
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, Q;
    cin >> N >> Q;
    next_node.resize(N);
    for (int i = 0; i < N; i++) {
        cin >> next_node[i];
        next_node[i]--;
    }
    
    visited.assign(N, 0);
    head.assign(N, -1);
    steps.assign(N, -1);
    loop_num.assign(N, -1);
    loop_pos.assign(N, -1);
    adj.resize(N);
    walk_in.assign(N, -1);
    walk_out.assign(N, -1);
    
    for (int i = 0; i < N; i++) if (visited[i] == 0) {
        // set up stack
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
        
        // condition on status of final node
        if (visited[st.back()] == 1) {
            // new loop has been found
            int critical_idx = st.size() - 1;
            do { critical_idx--; } while (st[critical_idx] != st.back());
            
            for (int i = st.size() - 2; i >= critical_idx; i--) {
                head[st[i]] = st[i];
                steps[st[i]] = 0;
                loop_num[st[i]] = loop_size.size();
            }
            for (int i = critical_idx - 1; i >= 0; i--) {
                head[st[i]] = st.back();
                steps[st[i]] = steps[st[i + 1]] + 1;
                loop_num[st[i]] = loop_size.size();
            }
            
            loop_size.push_back(st.size() - 1 - critical_idx);
            for (int i = critical_idx; i < st.size() - 1; i++) {
                loop_pos[st[i]] = i - critical_idx;
            }
        }
        else {
            // new segment connects to something dead
            for (int i = st.size() - 2; i >= 0; i--) {
                head[st[i]] = head[st.back()];
                steps[st[i]] = steps[st[i + 1]] + 1;
                loop_num[st[i]] = loop_num[st.back()];
            }
        }
        
        // kill off explored nodes
        for (int x : exploring_set) visited[x] = 2;
        exploring_set.clear();
    }
    
    // generate adj for Euler walks
    for (int i = 0; i < N; i++) {
        if (head[i] != i) {
            adj[next_node[i]].insert(i);
        }
    }
    for (int i = 0; i < N; i++) {
        if (head[i] == i) {
            cur_time = 0;
            walk(i);
        }
    }
    
    while (Q--) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        
        if (loop_num[A] != loop_num[B]) {
            cout << -1 << endl;
        }
        else if (head[A] == A) {
            // A is part of its loop
            if (head[B] != B) {
                cout << -1 << endl;
                continue;
            }
            int A_num = loop_pos[A], B_num = loop_pos[B], sz = loop_size[loop_num[A]];
            if (B_num >= A_num) cout << B_num - A_num << endl;
            else cout << B_num - A_num + sz << endl;
        }
        else if (head[B] == B) {
            // A is not part of the loop, but B is --> use C = head[A]
            int C = head[A];
            int C_num = loop_pos[C], B_num = loop_pos[B], sz = loop_size[loop_num[C]];
            if (B_num >= C_num) cout << B_num - C_num + steps[A] << endl;
            else cout << B_num - C_num + sz + steps[A] << endl;
        }
        else {
            // neither is part of its loop
            if (head[A] != head[B]) {
                cout << -1 << endl;
                continue;
            }
            int A_num = steps[A], B_num = steps[B];
            if (is_descendant(A, B)) cout << A_num - B_num << endl;
            else cout << -1 << endl;
        }
    }
    
    return 0;
}