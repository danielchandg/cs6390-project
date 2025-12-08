### `template.cpp`

My experimental set of C++ macros. This contains 26 macros for each letter `A` through `Z`. The full list of macros and their canonical expansions is as follows.

- `A` -> `auto`
- `B` -> `bool`
- `C` -> `char`
- `D` -> `double`
- `E` -> reverse for loop, e.g. `E(i, n)` -> `for(int i = n-1; i>=0; i--)`
- `F` -> for loop, e.g. `F(i, n)` -> `for(int i = 0; i<n; i++)`
- `G` -> `x.begin(), x.end()` (pair of begin/end iterators)
- `H` -> `x.size()`
- `I` -> `int`
- `J` -> `*min_element(x.begin(), x.end())`
- `K` -> `*max_element(x.begin(), x.end())`
- `L` -> `long long`
- `M` -> map constructor, e.g. `M(I, L)` -> `map<int, long long>`
- `N` -> `100005`
- `O` -> set constructor, e.g. `S(I)` -> `set<int>`
- `P` -> pair constructor, e.g. `P(D, I)` -> `pair<double, int>`
- `Q` -> queue constructor, e.g. `Q(P(I, i))` -> `queue<pair<int, int>>`
- `R` -> priority queue constructor, e.g. `R(I)` -> `priority_queue<int>`
- `S` -> `string`
- `T` -> tuple constructor, e.g. `T(int, bool, char)` -> `tuple<int, bool, char>`
- `U` -> helper function to remove duplicates from a vector or string, i.e. `U("banana") = "abn"`
- `V` -> vector constructor, e.g. `V(V(I))` -> `vector<vector<int>>`
- `W` -> Get sum of vector, i.e. `W({0, 1, 2, 3}) = 6`
- `X` -> fast input/output functions
- `Y` -> `2 * 10^{18}` (placeholder infinity value)
- `Z` -> `Mod<998244353>` (Modular arithmetic class)

### `submissions`

Submissions for a diverse set of algorithmic problems from CodeForces. The file name is the problem ID. For example, `4A.cpp` corresponds to the problem `https://codeforces.com/contest/4/problem/A`. Each file includes submissions from 3 users: **jiangly** (Lingyu Jiang), **maspy** (Masaki Nishimoto), and **DanielChang** (me). The file header includes metadata of time spent by each user and problem difficulty.

### `macros.json`

Macros and their canonical expansions for each of the 3 users.

### `results.json`

For each problem: problem name, problem difficulty, and submissions by 3 users. The 3 users are jiangly, maspy, and either DanielChang or DanielChang_experimental. Macro usage data for each user.

### Usage

Generate results: `python3 script.py ./submissions ./macros.json -o ./results.json`  

Create plots: `python3 plot_results.py`