#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

/*
SOLUTION

for each new blank square that is visited, store what direction was taken to get there
if there's a direction stored on B, it's possible + go backwards all the way until A
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
	cin >> N >> M;
	vector<string> grid(N);
	for (int i = 0; i < N; i++) cin >> grid[i];

	int a_x, a_y;
	vector<vector<int>> prev_dir(N, vector<int>(M, 2)); // 2 = no direction
	queue<pii> q;
	for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) if (grid[i][j] == 'A') {
		q.push({i, j});
		a_x = i;
		a_y = j;
		prev_dir[a_x][a_y] = 3; // stops A from being revisited
		break;
	}

	while (!q.empty()) {
		pii p = q.front();
		q.pop();
		for (int k = -2; k < 2; k++) {
			int dx = k % 2, dy = (k + 1) % 2;
			if (p.first + dx >= 0 && p.first + dx < N && p.second + dy >= 0 && p.second + dy < M && 
				grid[p.first + dx][p.second + dy] != '#' && prev_dir[p.first + dx][p.second + dy] == 2) {
					prev_dir[p.first + dx][p.second + dy] = k;
					q.push({p.first + dx, p.second + dy});
			}
		}
	}

	vector<char> directions = {'L', 'U', 'R', 'D'};
	for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) if (grid[i][j] == 'B') {
		if (prev_dir[i][j] == 2) {
			cout << "NO\n";
		}
		else {
			cout << "YES\n";
			int cur_x = i, cur_y = j;
			vector<char> ans_dir;
			while (!(cur_x == a_x && cur_y == a_y)) {
				int prior = prev_dir[cur_x][cur_y];
				ans_dir.push_back(directions[prior + 2]);
				cur_x -= (prior % 2);
				cur_y -= ((prior + 1) % 2);
			}
			reverse(ans_dir.begin(), ans_dir.end());
			cout << ans_dir.size() << endl;
			for (int i = 0; i < ans_dir.size(); i++) cout << ans_dir[i];
			cout << endl;
		}
	}

    return 0;
}