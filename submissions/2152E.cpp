// problem: E. Monotone Subsequence
// contest: Codeforces - Squarepoint Challenge (Codeforces Round 1055, Div. 1 + Div. 2)
// Problem difficulty: 2100

/**
* DanielChang
* Time spent: 1:16:28
*/

#include <bits/stdc++.h>
using namespace std;
#define ll long long

/*
Look for a increasing subarray of len n+1
if not found, find decreasing subsequence

Suppose we just remove skyscrapers and re-query
guaranteed to find decreasing subsequence after any initial skyscraper
*/

bool TEST = 0;

const int N = 10005;
int P[N];

vector<int> query(set<int> s){
	cout << "? " << size(s);
	for(auto d : s) cout << " " << d;
	cout << endl;
	if(TEST){
		vector<int> res;
		for(int i : s){
			if(res.empty() || P[i] > P[res.back()]){
				res.push_back(i);
			}
		}
		assert(!res.empty());
		cout << "RES: ";
		for(auto d : res) cout << d << ' ';
		cout << '\n';
		return res;
	}
	int c;
	cin >> c;
	if(c == -1) exit(0);
	vector<int> res(c);
	for(auto &d : res) cin >> d;
	return res;
}

int main(){
	ios::sync_with_stdio(false); cin.tie(0);
	int t;
	cin >> t;
	while(t--){
		int n;
		cin >> n;
		if(TEST){
			for(int i=1; i<=n*n+1; i++) cin >> P[i];
		}
		int m = n*n+1;
		vector<int> dec(m+1, 1), ptr(m+1);
		set<int> s;
		for(int i=1; i<=m; i++) s.insert(i);
		vector<int> ans{};
		while(true){
			assert(!s.empty());
			auto v = query(s);
			int c = size(v);
			if(c > n){
				ans = v;
				while((int)size(ans) > n+1) ans.pop_back();
				break;
			}
			assert(*begin(s) == v[0]);
			int j=0;
			for(int i : s){
				while(j+1<c && v[j+1] <= i) j++;
				if(v[j] < i){
					if(dec[v[j]] + 1 > dec[i]){
						dec[i] = dec[v[j]] + 1;
						ptr[i] = v[j];
					}
				}
			}
			for(int j : v){
				assert(s.count(j));
				s.erase(j);
			}
			bool done = 0;
			for(int i=1; i<=m && !done; i++){
				if(dec[i] > n){
					done = 1;
					int x = i;
					for(int j=0; j<=n; j++){
						assert(x);
						ans.push_back(x);
						x = ptr[x];
					}
					reverse(begin(ans), end(ans));
				}
			}
			if(done) break;
		}
		assert(int(size(ans)) == n+1);
		cout << "!";
		for(auto d : ans) cout << ' ' << d;
		cout << endl;
	}
}

/**
* jiangly
* Time spent: 9:30
*/

#include <bits/stdc++.h>

using i64 = long long;
using u64 = unsigned long long;
using u32 = unsigned;

using u128 = unsigned __int128;
using i128 = __int128;

std::vector<int> query(std::vector<int> s) {
    std::cout << "? " << s.size();
    for (auto i : s) {
        std::cout << " " << i + 1;
    }
    std::cout << std::endl;
    
    std::vector<int> t;
    int k;
    std::cin >> k;
    t.resize(k);
    for (int i = 0; i < k; i++) {
        std::cin >> t[i];
        t[i]--;
    }
    
    return t;
}

void answer(std::vector<int> s) {
    std::cout << "!";
    for (auto i : s) {
        std::cout << " " << i + 1;
    }
    std::cout << std::endl;
}

void solve() {
    int n;
    std::cin >> n;
    
    std::vector<int> vis(n * n + 1, n + 1);
    for (int i = 1; i <= n; i++) {
        std::vector<int> s;
        for (int j = 0; j < n * n + 1; j++) {
            if (vis[j] == n + 1) {
                s.push_back(j);
            }
        }
        auto t = query(s);
        
        if (t.size() > n) {
            t.resize(n + 1);
            answer(t);
            return;
        }
        for (auto j : t) {
            vis[j] = i;
        }
    }
    
    std::vector<int> ans;
    int x = std::find(vis.begin(), vis.end(), n + 1) - vis.begin();
    ans = {x};
    for (int i = x - 1; i >= 0; i--) {
        if (vis[i] == vis[x] - 1) {
            x = i;
            ans.push_back(x);
        }
    }
    std::reverse(ans.begin(), ans.end());
    answer(ans);
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    
    int t;
    std::cin >> t;
    
    while (t--) {
        solve();
    }
    
    return 0;
}

/**
* maspy
* Time spent: 23:12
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
  return (a < b ? a = b, 1 : 0);
}
template <class T, class S>
inline bool chmin(T &a, const S &b) {
  return (a > b ? a = b, 1 : 0);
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
// BEGIN: random/shuffle.hpp
#line 1 "random/shuffle.hpp"
#line 2 "random/shuffle.hpp"

template <typename T>
void shuffle(vc<T>& A) {
  FOR(i, len(A)) {
    int j = RNG(0, i + 1);
    if (i != j) swap(A[i], A[j]);
  }
}// END: random/shuffle.hpp
#line 6 "main.cpp"

void solve() {
#ifdef LOCAL
  ll N = RNG(2, 7);
  vc<int> god(N * N + 1);
  FOR(i, N * N + 1) god[i] = i;
  shuffle(god);
#else
  LL(N);
#endif

  auto ask = [&](vc<int> S) -> vc<int> {
    assert(len(S) > 0);
    FOR(k, len(S) - 1) assert(S[k] < S[k + 1]);
#ifdef LOCAL
    vc<int> resp;
    int ma = -1;
    FOR(i, len(S)) {
      if (chmax(ma, god[S[i]])) resp.eb(S[i]);
    }
    // SHOW(S, resp);
    return resp;
#endif

    for (auto& x : S) ++x;
    print("?", len(S), S);
    INT(k);
    VEC(int, I, k);
    for (auto& i : I) --i;
    return I;
  };

  vc<int> rest(N * N + 1, 1);
  vc<int> par(N * N + 1, -1);

  vc<int> S = [&]() -> vc<int> {
    FOR(iter, N) {
      vc<int> I;
      FOR(i, N * N + 1) if (rest[i]) I.eb(i);
      if (iter == N) break;
      vc<int> J = ask(I);
      if (len(J) >= N + 1) {
        J.resize(N + 1);
        return J;
      }
      for (auto& j : J) rest[j] = 0;

      FOR(k, len(J)) {
        int a = J[k], b = (k + 1 < len(J) ? J[k + 1] : N * N + 1);
        FOR(i, a, b) {
          if (rest[i]) par[i] = a;
        }
      }
    }
    vc<int> dec;
    FOR(i, N * N + 1) {
      if (rest[i]) {
        dec.eb(i);
        break;
      }
    }
    FOR(N) { dec.eb(par[dec.back()]); }
    reverse(all(dec));
    return dec;
  }();

#ifdef LOCAL
  // SHOW(god, S);
  assert(len(S) == N + 1);
  bool inc = 1, dec = 1;
  S = rearrange(god, S);
  FOR(i, N) inc = inc && (S[i] < S[i + 1]);
  FOR(i, N) dec = dec && (S[i] > S[i + 1]);
  assert(inc || dec);
#endif

  for (auto& x : S) ++x;
  print("!", S);
}

signed main() {
  INT(T);
  FOR(T) solve();
}// END: main.cpp
