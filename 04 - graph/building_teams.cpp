#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

/*
SOLUTION

for each uncolored node, set it to 1 and run a bfs
for each node in the queue (should be colored already!), if an adjacent node is uncolored, pick the opposite color and add it to the queue; otherwise, check that no contradiction has occured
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

	vector<int> color(N, 0);
	bool contradiction = false;
	for (int i = 0; i < N; i++) {
		if (color[i] != 0) continue;
		color[i] = 1;
		if (adj[i].size() == 0) continue;
		
		queue<int> q;
		q.push(i);
		while (!q.empty()) {
			int x = q.front();
			q.pop();
			for (int y : adj[x]) {
				if (color[y] != 0) {
					if (color[x] + color[y] != 3) {
						contradiction = true;
						break;
					}
				}
				else {
					color[y] = 3 - color[x];
					q.push(y);
				}
			}
		}
		if (contradiction) break;
	}

	if (contradiction) cout << "IMPOSSIBLE" << endl;
	else for (int i = 0; i < N; i++) cout << color[i] << " \n"[i + 1 == N];

    return 0;
}