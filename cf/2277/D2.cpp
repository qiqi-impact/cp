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

unordered_map<ll, ll> ans;
ll f(ll x) {
	if (x == 0) {
		return 0;
	}
	if (x == 2) {
		return 3;
	}
	// if (ans.find(x) != ans.end()) {
	// 	return ans[x];
	// }
	ll top = 1;
	ll ct = 1;
	while (top < x) {
		top = top * 2 + 1;
		ct++;
	}
	// cout << "asdfasdfdas" << top << x << endl;
	if (top == x) {
		// ans[x] = ct;
		return ct;
	}
	
	ll v = min(ct + (top - x), ct + f(x - top / 2 + 1));
	// ans[x] = v;
	return v;
}

void solve() {
	ll a, b;
	cin >> a >> b;
	ll sm = 0;
	for (int i = 0;i < 65;i++) {
		cout << i << " " << f(i) << endl;
	}
	// for (ll x = a;x <= b;x++) {
	// 	sm += f(x);
	// 	// cout << "dasfasdf" << f(x) << endl;
	// 	sm %= 998244353LL;
	// }
	cout << sm << endl;
}

int main() {
    cin.tie(0)->sync_with_stdio(false);
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}