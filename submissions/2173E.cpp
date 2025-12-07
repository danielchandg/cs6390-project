// problem: E. Shiro's Mirror Duel
// contest: Codeforces - Codeforces Round 1068 (Div. 2)
// Problem difficulty: 2200

/**
* DanielChang_experimental
* Time spent: 38:56
*/

// created: 2025-12-05 06:59:52
// 
// Powered by CP Editor (https://cpeditor.org)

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
#define N 4003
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

B test=0;

I main(){
	X;
	srand(time(NULL));
	I t;
	cin>>t;
	while(t--){
		I n;
		cin>>n;
		I ops=0;
		V(I) a(n+1), p(n+1);
		A op=[&](I x,I y){
			ops++;
			cout<<"? "<<x<<' '<<y<<endl;
			int u,v;
			if(test){
				if(rand()&1) u=x,v=y;
				else u=n-x+1,v=n-y+1;
			}
			else{
				cin>>u>>v;
			}
			swap(a[u],a[v]),p[a[u]]=u,p[a[v]]=v;
		};
		A f=[&](I i){
			return min(i,n+1-i);
		};
		F(i,1,n+1) cin>>a[i], p[a[i]]=i;
		F(i,1,n/2+1){
			I j=n+1-i;
			if(test){
				cout<<"solving "<<i<<' '<<j<<endl;
			}
			if(f(p[i])!=i&&f(p[j])!=i&&f(p[i])!=f(p[j])){
				if(n%2&&(p[i]==n/2+1||p[j]==n/2+1)){
					if(a[i]!=i&&a[i]!=j) op(n/2+1,i);
					else op(n/2+1,j);
				}
				else{
					op(p[i],n+1-p[j]);
					assert(f(p[i])==f(p[j]));
				}
			}
			assert(f(p[i])==i||f(p[j])==i||f(p[i])==f(p[j]));
			while(f(p[i])!=i||f(p[j])!=i){
				if(f(p[i])!=i){
					if(a[i]!=j) op(p[i],i);
					else op(p[i],j);
				}
				else{
					if(a[j]!=i) op(p[j],j);
					else op(p[j],i);
				}
			}
			assert(a[i]==i||a[i]==j);
			assert(a[j]==i||a[j]==j);
			if(a[i]!=i)op(i,j);
		}
		cout<<"!"<<endl;
	}
}

/**
* jiangly
* Time spent: 16:26
*/

#include <bits/stdc++.h>
#define ent '\n'
#define int long long

//#pragma GCC target("sse,sse2,sse3,ssse3,sse4,popcnt,abm,mmx,avx,tune=native")
//#pragma GCC optimize("Ofast,unroll-loops,fast-math,O3")

typedef long long ll;
using namespace std;

const int maxn = 5e5 + 12;

int p[maxn];
int n, m, k, cnt;

int ask(int x, int y) {
    cnt--;

    assert(cnt >= 0);

    cout << "? " << x << ' ' << y << endl;
    if(x > y) swap(x, y);
    int u, v;
    cin >> u >> v;

    swap(p[u], p[v]);

    if(u > v) swap(u, v);

    return (u == x && v == y);
}

mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());

void solve() {
    cin >> n;
    for(int i = 1; i <= n; i++) {
        cin >> p[i];
    }

    cnt = (5 * n) / 2 + 800;

    if(n % 2) {
        int x = (n + 1) / 2;
        while(p[x] != x) {
            int pos = 0;
            for(int i = 1; i <= n; i++) {
                if(p[i] == x) {
                    pos = i;
                }
            }

            ask(pos, x);
        }
    }

    while(!is_sorted(p + 1, p + n + 1)) {
        bool fg = false;
        for(int i = 1; i <= n; i++) {
            int x = i;
            while(p[i] != i) {
                if(!ask(i, p[i])) {
                    fg = true;
                    break;
                }
            }
            if(fg) break;
        }
    }

    for(int i = 1; i <= n; i++) {
        assert(p[i] == i);
    }

    cout << "!" << endl;
}

int32_t main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t = 1;

    cin >> t;
    while(t--){
        solve();
    }
}

/**
* maspy
* Time spent: 11:56
*/

// BEGIN: main.cpp
#line 1 "main.cpp"
// BEGIN: my_template.hpp
#line 1 "my_template.hpp"
#if defined(LOCAL)
#include <my_template_compiled.hpp>
#else
#if defined(__GNUC__)
#include <bits/allocator.h>
#pragma GCC optimize("Ofast,unroll-loops")
#pragma GCC target("avx2,popcnt")
#endif
#include <bits/stdc++.h>

using namespace std;

using ll = long long;
using u8 = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;
using i128 = __int128;
using u128 = unsigned __int128;
using f128 = __float128;

template <class T>
constexpr T infty = 0;
template <>
constexpr int infty<int> = 1'010'000'000;
template <>
constexpr ll infty<ll> = 2'020'000'000'000'000'000;
template <>
constexpr u32 infty<u32> = infty<int>;
template <>
constexpr u64 infty<u64> = infty<ll>;
template <>
constexpr i128 infty<i128> = i128(infty<ll>) * 2'000'000'000'000'000'000;
template <>
constexpr double infty<double> = numeric_limits<double>::infinity();
template <>
constexpr long double infty<long double> =
    numeric_limits<long double>::infinity();

using pi = pair<ll, ll>;
using vi = vector<ll>;
template <class T>
using vc = vector<T>;
template <class T>
using vvc = vector<vc<T>>;
template <class T>
using vvvc = vector<vvc<T>>;
template <class T>
using vvvvc = vector<vvvc<T>>;
template <class T>
using pq_max = priority_queue<T>;
template <class T>
using pq_min = priority_queue<T, vector<T>, greater<T>>;

#define vv(type, name, h, ...) \
  vector<vector<type>> name(h, vector<type>(__VA_ARGS__))
#define vvv(type, name, h, w, ...)   \
  vector<vector<vector<type>>> name( \
      h, vector<vector<type>>(w, vector<type>(__VA_ARGS__)))
#define vvvv(type, name, a, b, c, ...)       \
  vector<vector<vector<vector<type>>>> name( \
      a, vector<vector<vector<type>>>(       \
             b, vector<vector<type>>(c, vector<type>(__VA_ARGS__))))

// https://trap.jp/post/1224/
#define FOR1(a) for (ll _ = 0; _ < ll(a); ++_)
#define FOR2(i, a) for (ll i = 0; i < ll(a); ++i)
#define FOR3(i, a, b) for (ll i = a; i < ll(b); ++i)
#define FOR4(i, a, b, c) for (ll i = a; i < ll(b); i += (c))
#define FOR1_R(a) for (ll i = (a) - 1; i >= ll(0); --i)
#define FOR2_R(i, a) for (ll i = (a) - 1; i >= ll(0); --i)
#define FOR3_R(i, a, b) for (ll i = (b) - 1; i >= ll(a); --i)
#define overload4(a, b, c, d, e, ...) e
#define overload3(a, b, c, d, ...) d
#define FOR(...) overload4(__VA_ARGS__, FOR4, FOR3, FOR2, FOR1)(__VA_ARGS__)
#define FOR_R(...) overload3(__VA_ARGS__, FOR3_R, FOR2_R, FOR1_R)(__VA_ARGS__)

#define all(x) (x).begin(), (x).end()
#define len(x) ll(x.size())
#define elif else if

#define eb emplace_back
#define mp make_pair
#define mt make_tuple
#define fi first
#define se second

#define stoi stoll

int popcnt(int x) { return __builtin_popcount(x); }
int popcnt(u32 x) { return __builtin_popcount(x); }
int popcnt(ll x) { return __builtin_popcountll(x); }
int popcnt(u64 x) { return __builtin_popcountll(x); }
int popcnt_sgn(int x) { return (__builtin_parity(unsigned(x)) & 1 ? -1 : 1); }
int popcnt_sgn(u32 x) { return (__builtin_parity(x) & 1 ? -1 : 1); }
int popcnt_sgn(ll x) { return (__builtin_parityll(x) & 1 ? -1 : 1); }
int popcnt_sgn(u64 x) { return (__builtin_parityll(x) & 1 ? -1 : 1); }
// (0, 1, 2, 3, 4) -> (-1, 0, 1, 1, 2)
int topbit(int x) { return (x == 0 ? -1 : 31 - __builtin_clz(x)); }
int topbit(u32 x) { return (x == 0 ? -1 : 31 - __builtin_clz(x)); }
int topbit(ll x) { return (x == 0 ? -1 : 63 - __builtin_clzll(x)); }
int topbit(u64 x) { return (x == 0 ? -1 : 63 - __builtin_clzll(x)); }
// (0, 1, 2, 3, 4) -> (-1, 0, 1, 0, 2)
int lowbit(int x) { return (x == 0 ? -1 : __builtin_ctz(x)); }
int lowbit(u32 x) { return (x == 0 ? -1 : __builtin_ctz(x)); }
int lowbit(ll x) { return (x == 0 ? -1 : __builtin_ctzll(x)); }
int lowbit(u64 x) { return (x == 0 ? -1 : __builtin_ctzll(x)); }

template <typename T>
T kth_bit(int k) {
  return T(1) << k;
}
template <typename T>
bool has_kth_bit(T x, int k) {
  return x >> k & 1;
}

template <typename UINT>
struct all_bit {
  struct iter {
    UINT s;
    iter(UINT s) : s(s) {}
    int operator*() const { return lowbit(s); }
    iter &operator++() {
      s &= s - 1;
      return *this;
    }
    bool operator!=(const iter) const { return s != 0; }
  };
  UINT s;
  all_bit(UINT s) : s(s) {}
  iter begin() const { return iter(s); }
  iter end() const { return iter(0); }
};

template <typename UINT>
struct all_subset {
  static_assert(is_unsigned<UINT>::value);
  struct iter {
    UINT s, t;
    bool ed;
    iter(UINT s) : s(s), t(s), ed(0) {}
    UINT operator*() const { return s ^ t; }
    iter &operator++() {
      (t == 0 ? ed = 1 : t = (t - 1) & s);
      return *this;
    }
    bool operator!=(const iter) const { return !ed; }
  };
  UINT s;
  all_subset(UINT s) : s(s) {}
  iter begin() const { return iter(s); }
  iter end() const { return iter(0); }
};

template <typename T>
T floor(T a, T b) {
  return a / b - (a % b && (a ^ b) < 0);
}
template <typename T>
T ceil(T x, T y) {
  return floor(x + y - 1, y);
}
template <typename T>
T bmod(T x, T y) {
  return x - y * floor(x, y);
}
template <typename T>
pair<T, T> divmod(T x, T y) {
  T q = floor(x, y);
  return {q, x - q * y};
}

constexpr ll TEN[] = {
    1LL,
    10LL,
    100LL,
    1000LL,
    10000LL,
    100000LL,
    1000000LL,
    10000000LL,
    100000000LL,
    1000000000LL,
    10000000000LL,
    100000000000LL,
    1000000000000LL,
    10000000000000LL,
    100000000000000LL,
    1000000000000000LL,
    10000000000000000LL,
    100000000000000000LL,
    1000000000000000000LL,
};

template <typename T, typename U>
T SUM(const U &A) {
  return std::accumulate(A.begin(), A.end(), T{});
}

#define MIN(v) *min_element(all(v))
#define MAX(v) *max_element(all(v))
template <class C, class T>
inline long long LB(const C &c, const T &x) {
  return lower_bound(c.begin(), c.end(), x) - c.begin();
}
template <class C, class T>
inline long long UB(const C &c, const T &x) {
  return upper_bound(c.begin(), c.end(), x) - c.begin();
}
#define UNIQUE(x) \
  sort(all(x)), x.erase(unique(all(x)), x.end()), x.shrink_to_fit()

template <typename T>
T POP(deque<T> &que) {
  T a = que.front();
  que.pop_front();
  return a;
}
template <class T, class Container, class Compare>
T POP(priority_queue<T, Container, Compare> &que) {
  T a = que.top();
  que.pop();
  return a;
}
template <typename T>
T POP(vc<T> &que) {
  T a = que.back();
  que.pop_back();
  return a;
}

template <typename F>
ll binary_search(F check, ll ok, ll ng, bool check_ok = true) {
  if (check_ok) assert(check(ok));
  while (llabs(ok - ng) > 1) {
    auto x = (ng + ok) / 2;
    (check(x) ? ok : ng) = x;
  }
  return ok;
}
template <typename F>
double binary_search_real(F check, double ok, double ng, int iter = 100) {
  FOR(iter) {
    double x = (ok + ng) / 2;
    (check(x) ? ok : ng) = x;
  }
  return (ok + ng) / 2;
}

template <class T, class S>
inline bool chmax(T &a, const S &b) {
  T c = max<T>(a, b);
  bool changed = (c != a);
  a = c;
  return changed;
}
template <class T, class S>
inline bool chmin(T &a, const S &b) {
  T c = min<T>(a, b);
  bool changed = (c != a);
  a = c;
  return changed;
}

// ? は -1
vc<int> s_to_vi(const string &S, char first_char) {
  vc<int> A(S.size());
  FOR(i, S.size()) { A[i] = (S[i] != '?' ? S[i] - first_char : -1); }
  return A;
}

template <typename T, typename U>
vc<T> cumsum(const vc<U> &A, int off = 1) {
  int N = A.size();
  vc<T> B(N + 1);
  FOR(i, N) { B[i + 1] = B[i] + A[i]; }
  if (off == 0) B.erase(B.begin());
  return B;
}

// stable sort
template <typename T>
vc<int> argsort(const vc<T> &A) {
  vc<int> ids(len(A));
  iota(all(ids), 0);
  sort(all(ids),
       [&](int i, int j) { return (A[i] == A[j] ? i < j : A[i] < A[j]); });
  return ids;
}

// A[I[0]], A[I[1]], ...
template <typename T>
vc<T> rearrange(const vc<T> &A, const vc<int> &I) {
  vc<T> B(len(I));
  FOR(i, len(I)) B[i] = A[I[i]];
  return B;
}

template <typename T, typename... Vectors>
void concat(vc<T> &first, const Vectors &...others) {
  vc<T> &res = first;
  (res.insert(res.end(), others.begin(), others.end()), ...);
}
#endif
// END: my_template.hpp
#line 2 "main.cpp"
// BEGIN: other/io2.hpp
#line 1 "other/io2.hpp"
#define INT(...)   \
  int __VA_ARGS__; \
  IN(__VA_ARGS__)
#define LL(...)   \
  ll __VA_ARGS__; \
  IN(__VA_ARGS__)
#define STR(...)      \
  string __VA_ARGS__; \
  IN(__VA_ARGS__)
#define CHR(...)    \
  char __VA_ARGS__; \
  IN(__VA_ARGS__)
#define DBL(...)           \
  long double __VA_ARGS__; \
  IN(__VA_ARGS__)

#define VEC(type, name, size) \
  vector<type> name(size);    \
  read(name)
#define VV(type, name, h, w)                     \
  vector<vector<type>> name(h, vector<type>(w)); \
  read(name)

void read(int &a) { cin >> a; }
void read(long long &a) { cin >> a; }
void read(char &a) { cin >> a; }
void read(double &a) { cin >> a; }
void read(long double &a) { cin >> a; }
void read(string &a) { cin >> a; }
template <class T, class S>
void read(pair<T, S> &p) {
  read(p.first), read(p.second);
}
template <class T>
void read(vector<T> &a) {
  for (auto &i : a) read(i);
}
template <class T>
void read(T &a) {
  cin >> a;
}
void IN() {}
template <class Head, class... Tail>
void IN(Head &head, Tail &...tail) {
  read(head);
  IN(tail...);
}

template <typename T, typename U>
ostream &operator<<(ostream &os, const pair<T, U> &A) {
  os << A.fi << " " << A.se;
  return os;
}

template <typename T>
ostream &operator<<(ostream &os, const vector<T> &A) {
  for (size_t i = 0; i < A.size(); i++) {
    if (i) os << " ";
    os << A[i];
  }
  return os;
}

class CoutInitializer {
 public:
  CoutInitializer() { std::cout << std::defaultfloat << std::setprecision(15); }
};
static CoutInitializer cout_initializer;

void print() {
  cout << "\n";
  cout.flush();
}

template <class Head, class... Tail>
void print(Head &&head, Tail &&...tail) {
  cout << head;
  if (sizeof...(Tail)) cout << " ";
  print(forward<Tail>(tail)...);
}

#if defined(LOCAL)
template <class... Ts>
inline void _show_pack(const char *func, int line, const char *names,
                       Ts &&...args) {
  // [DEBUG] solve:123 のように先頭に出す
  cout << "[DEBUG " << func << ':' << line << "] ";

  const char *p = names;
  bool first = true;

  auto next_token = [&]() -> std::pair<const char *, const char *> {
    while (*p == ' ' || *p == ',') ++p;
    const char *l = p;
    while (*p && *p != ',') ++p;
    const char *r = p;
    return {l, r};
  };

  (
      [&] {
        auto [l, r] = next_token();
        while (r > l && r[-1] == ' ') --r;
        if (!first) cout << ' ';
        first = false;
        std::string name(l, r);
        cout << name << " = " << args;
      }(),
      ...);
  print();
}

#define SHOW(...) _show_pack(__func__, __LINE__, #__VA_ARGS__, __VA_ARGS__)
#else
#define SHOW(...)
#endif

void YES(bool t = 1) { print(t ? "YES" : "NO"); }
void NO(bool t = 1) { YES(!t); }
void Yes(bool t = 1) { print(t ? "Yes" : "No"); }
void No(bool t = 1) { Yes(!t); }
void yes(bool t = 1) { print(t ? "yes" : "no"); }
void no(bool t = 1) { yes(!t); }
// END: other/io2.hpp
#line 3 "main.cpp"

// BEGIN: random/base.hpp
#line 1 "random/base.hpp"

u64 RNG_64() {
  static u64 x_ = u64(chrono::duration_cast<chrono::nanoseconds>(chrono::high_resolution_clock::now().time_since_epoch()).count()) * 10150724397891781847ULL;
  x_ ^= x_ << 7;
  return x_ ^= x_ >> 9;
}

u64 RNG(u64 lim) { return RNG_64() % lim; }

ll RNG(ll l, ll r) { return l + RNG_64() % (r - l); }
// END: random/base.hpp
#line 5 "main.cpp"

void solve() {
  LL(N);
  VEC(ll, A, N);
  for (auto& x : A) --x;

  ll QLE = 0;
  auto ASK = [&](ll x, ll y) -> void {
    ++QLE;
#ifdef LOCAL
    ll k = RNG(0, 2);
    if (k == 0) {
      swap(A[x], A[y]);
    } else {
      swap(A[N - 1 - x], A[N - 1 - y]);
    }
    return;
#endif
    print("?", 1 + x, 1 + y);
    INT(a, b);
    --a, --b;
    swap(A[a], A[b]);
  };

  ll L = 0, R = N;
  while (L < R) {
    if (A[L] == L && A[R - 1] == R - 1) {
      ++L, --R;
      continue;
    }
    vc<int> pos(N);
    FOR(i, N) pos[A[i]] = i;
    if (pos[L] != L) {
      ASK(L, pos[L]);
      continue;
    }
    ASK(R - 1, pos[R - 1]);
  }

  print("!");
}

signed main() {
  INT(T);
  FOR(T) solve();
}// END: main.cpp
