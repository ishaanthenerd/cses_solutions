#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
 
/*
SOLUTION

use the following heuristic: (1) less legal moves is better (Warnsdorff's rule) and (2) among those that are equal, closer to the center is better
*/

int order[8][8];
int degree[8][8];
int rings[8][8];
vector<vector<vector<pii>>> directions;
 
bool dfs(int x, int y) {
    sort(directions[x][y].begin(), directions[x][y].end(), [&](const pii a, const pii b) {
        if (degree[a.first][a.second] != degree[b.first][b.second]){
            return degree[a.first][a.second] < degree[b.first][b.second];
        }
        else {
            return rings[a.first][a.second] > rings[b.first][b.second];
        }
    });
    for (int i = 0; i < directions[x][y].size(); i++) {
        pii p = directions[x][y][i];
        if (order[p.first][p.second] == 0) {
            degree[x][y]--;
            degree[p.first][p.second]--;
            order[p.first][p.second] = order[x][y] + 1;
            if (order[p.first][p.second] == 64) return true;
            bool ans_found = dfs(p.first, p.second);
            if (ans_found) return true;
            degree[x][y]++;
            degree[p.first][p.second]++;
            order[p.first][p.second] = 0;
        }
    }
    return false;
}
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
 
    int X, Y;
    cin >> Y >> X;
    X--;
    Y--;
 
    directions.assign(8, vector<vector<pii>>(8, vector<pii>()));
    for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) degree[i][j] = 0;
    vector<pii> dir = {{1, 2}, {1, -2}, {-1, 2}, {-1, -2}, {2, 1}, {2, -1}, {-2, 1}, {-2, -1}};
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            for (pii p : dir) {
                if (i + p.first >= 0 && i + p.first < 8 && j + p.second >= 0 && j + p.second < 8) {
                    directions[i][j].push_back({i + p.first, j + p.second});
                    degree[i][j]++;
                }
            }
        }
    }
 
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            rings[i][j] = min(min(i, 7 - i), min(j, 7 - j));
        }
    }
 
    for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) order[i][j] = 0;
    order[X][Y] = 1;
    bool solution_found = dfs(X, Y);
    for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) cout << order[i][j] << " \n"[j == 7];
 
    return 0;
}