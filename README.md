### `submissions`

Submissions for a diverse set of algorithmic problems from CodeForces. The file name is the problem ID. For example, `4A.cpp` corresponds to the problem `https://codeforces.com/contest/4/problem/A`. Each file includes submissions from 3 users: **jiangly** (Lingyu Jiang), **maspy** (Masaki Nishimoto), and **DanielChang** (me). The file header includes metadata of time spent by each user and problem difficulty.

### `macros.json`

Macros and their canonical expansions for each of the 3 users.

### Usage

Generate results: `python3 script.py ./submissions ./macros.json -o ./results.json`