#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

/*
SOLUTION

run bfs from node 1, keeping track of the previous node at each step
if node N is reachable, reconstruct the path back to the start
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
		adj[B].push_back(A);
	}

	vector<int> previous(N, -1);
	queue<int> q;
	q.push(0);
	while (!q.empty()) {
		int x = q.front();
		q.pop();
		for (int y : adj[x]) {
			if (previous[y] == -1) {
				previous[y] = x;
				q.push(y);
			}
		}
	}

	if (previous.back() == -1) cout << "IMPOSSIBLE" << endl;
	else {
		vector<int> path = {N - 1};
		while (path.back() != 0) path.push_back(previous[path.back()]);
		reverse(path.begin(), path.end());
		cout << path.size() << endl;
		for (int i = 0; i < path.size(); i++) cout << path[i] + 1 << " \n"[i + 1 == path.size()];
	}
    
    return 0;
}