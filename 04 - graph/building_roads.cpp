#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;

/*
SOLUTION

store connections in a DSU; if there is more than one root, connect a single hub root to all other roots
*/

struct DSU {
	// if e[i] < 0, i is a root and e[i] has the tree size; otherwise, e[i] holds i's parent
	vector<int> e;
	DSU(int n) : e(n, -1) {}
	int find(int x) {
		while (e[x] >= 0) x = e[x];
		return x;
	}
	void join(int x, int y) {
		x = find(x);
		y = find(y);
		if (x == y) return;
		if (e[x] > e[y]) swap(x, y);
		e[x] += e[y];
		e[y] = x;
	}
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, M;
	cin >> N >> M;
	DSU d(N);
	for (int i = 0; i < M; i++) {
		int A, B;
		cin >> A >> B;
		A--;
		B--;
		d.join(A, B);
	}

	vector<int> roots;
	for (int i = 0; i < N; i++) if (d.e[i] < 0) roots.push_back(i);
	cout << roots.size() - 1 << endl;
	for (int i = 1; i < roots.size(); i++) cout << roots[0] + 1 << " " << roots[i] + 1 << endl;

    return 0;
}