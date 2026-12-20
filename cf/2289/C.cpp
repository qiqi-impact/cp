#include <bits/stdc++.h>

#define sz(x) int((x).size())
#define pb push_back
#define all(x) (x).begin(), (x).end()
#define lb lower_bound
#define ub upper_bound

using namespace std;
using ll = long long;
using db = long double;
using str = string;

#define tcT template<class T
#define tcTU tcT, class U
// ^ lol this makes everything look weird but I'll try it
tcT> using V = vector<T>;
tcT, size_t SZ> using AR = array<T,SZ>;
struct chash { // splitmix64, randomized per run
	static uint64_t splitmix64(uint64_t x) {
		x += 0x9e3779b97f4a7c15;
		x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9;
		x = (x ^ (x >> 27)) * 0x94d049bb133111eb;
		return x ^ (x >> 31);
	}
	size_t operator()(uint64_t x) const {
		static const uint64_t FIXED = chrono::steady_clock::now().time_since_epoch().count();
		return splitmix64(x + FIXED);
	}
};
tcTU, class H = chash> using UM = unordered_map<T,U,H>;
using umi = UM<int,int>;
using uml = UM<ll,ll>;

using vi = vector<int>;
using vvi = vector<vi>;
using vll = vector<ll>;
using vvll = vector<vll>;

using pi = pair<int,int>;
using pl = pair<ll,ll>;
using pd = pair<db,db>;

tcT> int lwb(V<T>& a, const T& b) { return int(lb(all(a),b)-bg(a)); }
tcT> int upb(V<T>& a, const T& b) { return int(ub(all(a),b)-bg(a)); }

// loops
#define FOR(i,a,b) for (int i = (a); i < (b); ++i)
#define F0R(i,a) FOR(i,0,a)

// bitwise ops
// also see https://gcc.gnu.org/onlinedocs/gcc/Other-Builtins.html
constexpr int pct(int x) { return __builtin_popcount(x); } // # of bits set
constexpr int bits(int x) { // assert(x >= 0); // make C++11 compatible until USACO updates ...
	return x == 0 ? 0 : 31-__builtin_clz(x); } // floor(log2(x)) 

tcTU> T fstTrue(T lo, T hi, U f) {
	++hi; assert(lo <= hi); // assuming f is increasing
	while (lo < hi) { // find first index such that f is true 
		T mid = lo+(hi-lo)/2;
		f(mid) ? hi = mid : lo = mid+1; 
	} 
	return lo;
}
tcTU> T lstTrue(T lo, T hi, U f) {
	--lo; assert(lo <= hi); // assuming f is decreasing
	while (lo < hi) { // find first index such that f is true 
		T mid = lo+(hi-lo+1)/2;
		f(mid) ? lo = mid : hi = mid-1;
	} 
	return lo;
}
tcT> void remDup(vector<T>& v) { // sort and remove duplicates
	sort(all(v)); v.erase(unique(all(v)),end(v)); }
tcTU> void erase(T& t, const U& u) { // don't erase
	auto it = t.find(u); assert(it != end(t));
	t.erase(it); } // element that doesn't exist from (multi)set

namespace output {
	void pr(int x) { cout << x; }
	void pr(long x) { cout << x; }
	void pr(ll x) { cout << x; }
	void pr(unsigned x) { cout << x; }
	void pr(unsigned long x) { cout << x; }
	void pr(unsigned long long x) { cout << x; }
	void pr(float x) { cout << x; }
	void pr(double x) { cout << x; }
	void pr(db x) { cout << x; }
	void pr(char x) { cout << x; }
	void pr(const char* x) { cout << x; }
	void pr(const string& x) { cout << x; }
	void pr(bool x) { pr(x ? "true" : "false"); }
	void pr(short x) { cout << x; }
	void pr(unsigned short x) { cout << x; }
	void pr(unsigned char x) { cout << (int)x; }
	template<class T> void pr(const complex<T>& x) { cout << x; }

	// 1) declare every template overload first
	template<class T1, class T2> void pr(const pair<T1,T2>& x);
	template<class... Ts> void pr(const tuple<Ts...>& t);
	template<class T> void pr(const T& x);

	// 2) then define them, in any order
	template<class T, class... Ts> void pr(const T& t, const Ts&... ts) { 
		pr(t); pr(ts...); 
	}
	template<class T1, class T2> void pr(const pair<T1,T2>& x) { 
		pr("{",x.first,", ",x.second,"}"); 
	}
	template<class... Ts> void pr(const tuple<Ts...>& t) {
		pr("{"); int i = 0;
		apply([&](const auto&... a) { ((pr(i++ ? ", " : ""), pr(a)), ...); }, t);
		pr("}");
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

const int MX = 200001;
vll scomb(MX, 0);

void solve() {
	int n;
	cin >> n;

	vi perm(n);
	F0R(i,n) {
		int x;
		cin >> x;
		perm[x-1] = i;
	}

	ll tot = (ll)n * (n + 1) / 2;

	set<int> idx;
	idx.insert(-1);
	idx.insert(n);
	for (auto x: perm) {
		idx.insert(x);
		auto it = idx.find(x);
		it--;
		int l = *it;
		it++;
		it++;
		int r = *it;
		// pr(l," ",x," ",r,"\n");
		if (r - l > 2) {
			int ramp = min(x - l - 1, r - x - 1);
			int flat = (r - l - 1) - 2 * ramp;
			// cout << ramp << " " << flat << endl;
			tot -= 2 * scomb[ramp];
			if (ramp > 0) tot -= (ll)(ramp + 1) * flat;
			// cout << "sub " << (2 * scomb[ramp]) + ((ll)(ramp + 1) * flat) << endl;
		}
		
	}
	cout << tot << endl;
}

int main() {
    cin.tie(0)->sync_with_stdio(false);

	FOR(i, 2, MX) {
		scomb[i] = scomb[i - 1] + i;
	}

    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}