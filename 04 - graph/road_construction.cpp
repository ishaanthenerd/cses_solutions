#include <bits/stdc++.h>
using namespace std;
using ll = long long;
 
/*
SOLUTION

counting components is straightforward, just check the DSU
finding the largest component requires a segtree on the internal DSU array
*/

struct ST {
    int n;
    vector<int> a, st;
    ST() : n(0) {}
    ST(vector<int> b) : n(b.size()), a(b), st(4 * n, 0) { for (int i = 0; i < n; i++) update(i, a[i]); }
    void update(int idx, int val, int pos = 1, int left = 0, int right = -1) {
        if (right == -1) right += n;
        if (left == right) a[idx] = st[pos] = val;
        else {
            int mid = (left + right) / 2;
            if (idx <= mid) update(idx, val, 2 * pos, left, mid);
            else update(idx, val, 2 * pos + 1, mid + 1, right);
            st[pos] = min(st[2 * pos], st[2 * pos + 1]);
        }
    }
    int query(int ql, int qr, int pos = 1, int left = 0, int right = -1) {
        if (right == -1) right += n;
        if (right < ql || qr < left) return INT_MAX;
        if (ql <= left && right <= qr) return st[pos];
        int mid = (left + right) / 2;
        return min(query(ql, qr, 2 * pos, left, mid), query(ql, qr, 2 * pos + 1, mid + 1, right));
    }
};
 
struct DSU {
    ST e;
    DSU(int N) : e(vector<int>(N, -1)) {}
    int find(int x) {
        while (true) {
            int y = e.query(x, x);
            if (y < 0) return x;
            x = y;
        }
    }
    bool join(int x, int y) {
        x = find(x);
        y = find(y);
        if (x == y) return false;
        if (e.a[x] > e.a[y]) swap(x, y);
        e.update(x, e.a[x] + e.a[y]);
        e.update(y, x);
        return true;
    }
};
 
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N, M;
    cin >> N >> M;
    DSU d(N);
    
    int components = N;
    while (M--) {
        int A, B;
        cin >> A >> B;
        A--;
        B--;
        bool joined = d.join(A, B);
        if (joined) components--;
        cout << components << " " << -d.e.st[1] << endl;
    }
    
    return 0;
}