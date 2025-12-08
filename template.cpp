// Author: DanielChang

#include <bits/stdc++.h>
using namespace std;

template<long long mod> struct Mod {
	long long x;
	Mod(long long xx) : x(xx) {}
	Mod operator+(Mod b) { return Mod((x + b.x) % mod); }
	Mod operator-(Mod b) { return Mod((x - b.x + mod) % mod); }
	Mod operator*(Mod b) { return Mod((x * b.x) % mod); }
	Mod operator/(Mod b) { return *this * invert(b); }
	long long euclid(long long a, long long b, long long &_x, long long &_y) {
		if (!b) return _x = 1, _y = 0, a;
		long long d = euclid(b, a % b, _y, _x);
		return _y -= a/b * _x, d;
	}
	Mod invert(Mod a) {
		long long _x, _y, g = euclid(a.x, mod, _x, _y);
		assert(g == 1); return Mod((_x + mod) % mod);
	}
	Mod operator^(long long e) {
		if (!e) return Mod(1);
		Mod r = *this ^ (e / 2); r = r * r;
		return e&1 ? *this * r : r;
	}
};

#define FOR1(a) for (I _ = 0; _ < a; ++_)
#define FOR2(i, a) for (I i = 0; i < a; ++i)
#define FOR3(i, a, b) for (I i = a; i < b; ++i)
#define FOR4(i, a, b, c) for (I i = a; i < b; i += c)
#define FOR1_R(a) for (I _ = a - 1; _ >= 0; --_)
#define FOR2_R(i, a) for (I i = a - 1; i >= 0; --i)
#define FOR3_R(i, a, b) for (I i = b - 1; i >= a; --i)
#define TUPLE3(a, b, c) tuple<a, b, c>
#define TUPLE4(a, b, c, d) tuple<a, b, c, d>
#define TUPLE5(a, b, c, d, e) tuple<a, b, c, d>
#define overload4(a, b, c, d, e, ...) e
#define overload3(a, b, c, d, ...) d

//...............Macros start here..................

#define A auto
#define B bool
#define C char
#define D double
#define E(...) overload3(__VA_ARGS__, FOR3_R, FOR2_R, FOR1_R)(__VA_ARGS__)
#define F(...) overload4(__VA_ARGS__, FOR4, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define G(x) (x).begin(), (x).end()
#define H(x) (I)((x).size())
#define I int
#define J(x) *min_element(G(x))
#define K(x) *max_element(G(x))
#define L long long
#define M(x,y) map<x,y>
#define N 1000005
#define O(x) set<x>
#define P(x,y) pair<x,y>
#define Q(x) queue<x>
#define R(x) priority_queue<x>
#define S string
#define T(...) overload3(__VA_ARGS__, TUPLE3, TUPLE4, TUPLE5)(__VA_ARGS__)
#define U(x) sort(G(x)), x.erase(unique(G(x)), x.end())
#define V(x) vector<x>
#define W(x) accumulate(G(x), 0ll)
#define X ios::sync_with_stdio(false); cin.tie(0);
#define Y ((L)2e18+5)
#define Z Mod<998244353>

//.......................Main........................

I main(){
	
}