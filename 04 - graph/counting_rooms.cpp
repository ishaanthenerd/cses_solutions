#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

/*
SOLUTION

just flood fill on any unvisited empty cell with bfs & count the number of times the bfs is run
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
	cin >> N >> M;
	vector<string> grid(N);
	for (int i = 0; i < N; i++) cin >> grid[i];

	vector<vector<bool>> visited(N, vector<bool>(M, false));
	int ans = 0;
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			if (!visited[i][j] && grid[i][j] == '.') {
				ans++;
				visited[i][j] = true;
				queue<pii> q;
				q.push({i, j});
				while (!q.empty()) {
					pii p = q.front();
					q.pop();
					for (int k = -2; k < 2; k++) {
						int dx = k % 2, dy = (k + 1) % 2;
						if (p.first + dx >= 0 && p.first + dx < N && p.second + dy >= 0 && p.second + dy < M && !visited[p.first + dx][p.second + dy] && grid[p.first + dx][p.second + dy] != '#') {
							visited[p.first + dx][p.second + dy] = true;
							q.push({p.first + dx, p.second + dy});
						}
					}
				}
			}
		}
	}
	cout << ans << endl;

    return 0;
}