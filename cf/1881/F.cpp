#include <bits/stdc++.h>

#define sz(x) (x).size()
#define pb push_back
#define all(x) (x).begin(), (x).end()

using namespace std;
using ll = long long;
using ld = long double;
using vi = vector<int>;
using vvi = vector<vi>;
using vll = vector<ll>;
using vvll = vector<vll>;
using pii = pair<int, int>;

namespace output {
	void pr(int x) { cout << x; }
	void pr(long x) { cout << x; }
	void pr(ll x) { cout << x; }
	void pr(unsigned x) { cout << x; }
	void pr(unsigned long x) { cout << x; }
	void pr(unsigned long long x) { cout << x; }
	void pr(float x) { cout << x; }
	void pr(double x) { cout << x; }
	void pr(ld x) { cout << x; }
	void pr(char x) { cout << x; }
	void pr(const char* x) { cout << x; }
	void pr(const string& x) { cout << x; }
	void pr(bool x) { pr(x ? "true" : "false"); }
	template<class T> void pr(const complex<T>& x) { cout << x; }
	
	template<class T1, class T2> void pr(const pair<T1,T2>& x);
	template<class T> void pr(const T& x);
	
	template<class T, class... Ts> void pr(const T& t, const Ts&... ts) { 
		pr(t); pr(ts...); 
	}
	template<class T1, class T2> void pr(const pair<T1,T2>& x) { 
		pr("{",x.first,", ",x.second,"}"); 
	}
	template<class T> void pr(const T& x) { 
		pr("{"); // const iterator needed for vector<bool>
		bool fst = 1; for (const auto& a: x) pr(!fst?", ":"",a), fst = 0; 
		pr("}");
	}
	
	void ps() { pr("\n"); } // print w/ spaces
	template<class T, class... Ts> void ps(const T& t, const Ts&... ts) { 
		pr(t); if (sizeof...(ts)) pr(" "); ps(ts...); 
	}
	
	void pc() { pr("]\n"); } // debug w/ commas
	template<class T, class... Ts> void pc(const T& t, const Ts&... ts) { 
		pr(t); if (sizeof...(ts)) pr(", "); pc(ts...); 
	}
	#define dbg(x...) pr("[",#x,"] = ["), pc(x);
}

using namespace output;

void solve() {
    unordered_map<int, unordered_set<int>> m;
	int k, n;
	cin >> n >> k;

	

	unordered_set<int> y;
	for (int i = 0;i < k;i++) {
		int t;
		cin >> t;
		t--;
		y.insert(t);
	}

	

	for (int i = 0;i < n - 1;i++) {
		int a, b;
		cin >> a >> b;
		a--; b--;
		m[a].insert(b);
		m[b].insert(a);
	}

	if (n == 1) {
		cout << 0 << endl;
		return;
	}

	int p;
	for (int i = 0;i < n;i++) {
		if (m[i].size() == 1) {
			p = i;
			break;
		}
	}

	// cout << "x" << p << endl;

	vector<int> dist(n, 1e9);
	dist[p] = 0;
	vector<int> q(1, p);
	int mxm = -1;
	int mv = -1;

	if (y.find(p) != y.end()) {
		mxm = 0;
		mv = p;
	}

	int cur = 0;
	while (cur < q.size()) {
		int v = q[cur];
		for (auto e : m[v]) {
			if (dist[e] > dist[v] + 1) {
				q.pb(e);
				dist[e] = dist[v] + 1;
				if (y.find(e) != y.end() && dist[e] > mxm) {
					mxm = dist[e];
					mv = e;
				}
			}
		}
		cur++;
	}
	
	p = mv;
	// cout << "x" << p << endl;

	dist = vector<int>(n, 1e9);
	dist[p] = 0;
	q = vector<int>(1, p);
	mxm = 0;
	mv = p;
	cur = 0;
	while (cur < q.size()) {
		int v = q[cur];
		for (auto e : m[v]) {
			if (dist[e] > dist[v] + 1) {
				q.pb(e);
				dist[e] = dist[v] + 1;
				if (y.find(e) != y.end() && dist[e] > mxm) {
					mxm = dist[e];
					mv = e;
				}
			}
		}
		cur++;
	}
	cout << (mxm + 1) / 2 << endl;
	return;



	// deque<int> to_remove;
	// for (int i = 0;i < n;i++) {
	// 	if (m[i].size() == 1 && y.find(i) == y.end()) {
	// 		to_remove.pb(i);
	// 	}
	// }
	// while (!to_remove.empty()) {
	// 	to_remove.
	// }
}

int main() {
    cin.tie(0)->sync_with_stdio(false);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}