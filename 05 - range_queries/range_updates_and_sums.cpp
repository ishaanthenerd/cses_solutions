#include <bits/stdc++.h>
using namespace std;

/*
SOLUTION

use a lazy segtree and win
*/

// START OF TEMPLATE

#define rep(i, a, b) for(ll i = a; i < (b); ++i)
#define all(x) begin(x), end(x)
#define sz(x) ll(size(x))
typedef long long ll;
typedef pair<ll, ll> pii;
typedef vector<ll> vi;

char buf[450 << 20] alignas(16);
size_t buf_ind = sizeof buf;

template<class T> struct small {
	typedef T value_type;
	small() {}
	template<class U> small(const U&) {}
	T* allocate(size_t n) {
		buf_ind -= n * sizeof(T);
		buf_ind &= 0 - alignof(T);
		return (T*)(buf + buf_ind);
	}
	void deallocate(T*, size_t) {}};

const ll inf = 1e9;
struct Node {
	Node *l = 0, *r = 0;
	ll lo, hi, mset = inf, madd = 0, val = 0;
	Node(ll lo,ll hi):lo(lo),hi(hi){} // Large llerval of 0
	Node(vi& v, ll lo, ll hi) : lo(lo), hi(hi) {
		if (lo + 1 < hi) {
			ll mid = lo + (hi - lo)/2;
			l = new Node(v, lo, mid); r = new Node(v, mid, hi);
			val = l->val + r->val;
		}
		else val = v[lo];
	}

	ll query(ll L, ll R) {
		if (R <= lo || hi <= L) return 0;
		if (L <= lo && hi <= R) return val;
		push();
		return l->query(L, R) + r->query(L, R);
	}
	void set(ll L, ll R, ll x) {
		if (R <= lo || hi <= L) return;
		if (L <= lo && hi <= R) mset = x, val = x * (hi - lo), madd = 0;
		else {
			push(), l->set(L, R, x), r->set(L, R, x);
			val = l->val + r->val;
		}}
	void add(ll L, ll R, ll x) {
		if (R <= lo || hi <= L) return;
		if (L <= lo && hi <= R) {
			if (mset != inf) mset += x;
			else madd += x;
			val += x * (hi - lo);
		}
		else {
			push(), l->add(L, R, x), r->add(L, R, x);
			val = l->val + r->val;
		}}
	void push() {
		if (!l) {
			ll mid = lo + (hi - lo)/2;
			l = new Node(lo, mid); r = new Node(mid, hi);
		}
		if (mset != inf)
			l->set(lo,hi,mset), r->set(lo,hi,mset), mset = inf;
		else if (madd)
			l->add(lo,hi,madd), r->add(lo,hi,madd), madd = 0;
	}};

// END OF TEMPLATE

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    ll N, Q;
    cin >> N >> Q;
    vector<ll> v(N);
    for (ll i = 0; i < N; i++) cin >> v[i];
    Node* tr = new Node(v, 0, sz(v));

    while (Q--) {
        ll tp;
        cin >> tp;
        if (tp == 1) {
            ll a, b, x;
            cin >> a >> b >> x;
            a--;
            tr->add(a, b, x);
        }
        else if (tp == 2) {
            ll a, b, x;
            cin >> a >> b >> x;
            a--;
            tr->set(a, b, x);
        }
        else {
            ll a, b;
            cin >> a >> b;
            a--;
            cout << tr->query(a, b) << endl;
        }
    }

    return 0;
}