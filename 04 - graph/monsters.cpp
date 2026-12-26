#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

/*
SOLUTION

the only reachable squares are the ones that are closer to you than any monster
all other squares are blocked, so convert them into walls and run a final BFS to reach the edge
*/

bool in_bounds(int x, int y, int r, int c) { return x >= 0 && x < r && y >= 0 && y < c; }
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    vector<string> grid(N);
    for (int i = 0; i < N; i++) cin >> grid[i];
    
    vector<vector<int>> human_steps(N, vector<int>(M, INT_MAX));
    queue<pii> q;
    int a_x = -1, a_y = -1;
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) if (grid[i][j] == 'A') {
        q.push({i, j});
        a_x = i;
        a_y = j;
        human_steps[a_x][a_y] = 0;
        break;
    }
    while (!q.empty()) {
        pii p = q.front();
        q.pop();
        for (int k = -2; k < 2; k++) {
            int dx = k % 2, dy = (k + 1) % 2;
            if (in_bounds(p.first + dx, p.second + dy, N, M) && grid[p.first + dx][p.second + dy] != '#' && human_steps[p.first + dx][p.second + dy] == INT_MAX) {
                human_steps[p.first + dx][p.second + dy] = human_steps[p.first][p.second] + 1;
                q.push({p.first + dx, p.second + dy});
            }
        }
    }
    
    vector<vector<int>> monster_steps(N, vector<int>(M, INT_MAX));
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) if (grid[i][j] == 'M') {
        q.push({i, j});
        monster_steps[i][j] = 0;
    }
    while (!q.empty()) {
        pii p = q.front();
        q.pop();
        for (int k = -2; k < 2; k++) {
            int dx = k % 2, dy = (k + 1) % 2;
            if (in_bounds(p.first + dx, p.second + dy, N, M) && grid[p.first + dx][p.second + dy] != '#' && monster_steps[p.first + dx][p.second + dy] == INT_MAX) {
                monster_steps[p.first + dx][p.second + dy] = monster_steps[p.first][p.second] + 1;
                q.push({p.first + dx, p.second + dy});
            }
        }
    }
    
    for (int i = 0; i < N; i++) for (int j = 0; j < M; j++) if (grid[i][j] != '#' && human_steps[i][j] >= monster_steps[i][j]) grid[i][j] = '#';
    
    vector<vector<int>> previous(N, vector<int>(M, 2));
    q.push({a_x, a_y});
    previous[a_x][a_y] = 3;
    while (!q.empty()) {
        pii p = q.front();
        q.pop();
        for (int k = -2; k < 2; k++) {
            int dx = k % 2, dy = (k + 1) % 2;
            if (in_bounds(p.first + dx, p.second + dy, N, M) && grid[p.first + dx][p.second + dy] != '#' && previous[p.first + dx][p.second + dy] == 2) {
                previous[p.first + dx][p.second + dy] = k;
                q.push({p.first + dx, p.second + dy});
            }
        }
    }
    
    int final_x = -1, final_y = -1;
    for (int i = 0; i < N; i++) {
        if (previous[i][0] != 2) {
            final_x = i;
            final_y = 0;
            break;
        }
        if (previous[i][M - 1] != 2) {
            final_x = i;
            final_y = M - 1;
            break;
        }
    }
    for (int j = 0; j < M; j++) {
        if (previous[0][j] != 2) {
            final_x = 0;
            final_y = j;
            break;
        }
        if (previous[N - 1][j] != 2) {
            final_x = N - 1;
            final_y = j;
            break;
        }
    }
    
    vector<char> directions = {'L', 'U', 'R', 'D'};
    if (final_x == -1) {
        cout << "NO" << endl;
    }
    else {
        cout << "YES" << endl;
        vector<char> final_dir;
        int cur_x = final_x, cur_y = final_y;
        while (cur_x != a_x || cur_y != a_y) {
            int k = previous[cur_x][cur_y];
            final_dir.push_back(directions[k + 2]);
            cur_x -= k % 2;
            cur_y -= (k + 1) % 2;
        }
        reverse(final_dir.begin(), final_dir.end());
        cout << final_dir.size() << endl;
        for (char c : final_dir) cout << c;
        cout << endl;
    }
    
    return 0;
}
