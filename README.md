# CodeVita Templates 🏆

Battle-tested, contest-ready competitive programming templates for **TCS CodeVita** (3-hour format), supporting **C++17** and **Python 3**.

> [!IMPORTANT]
> CodeVita requires exact public file URLs when referencing external or boilerplate code. Every algorithm lives in its own standalone file — use the direct GitHub links in the table below.

---

## 📋 Quick Reference Table

| Algorithm | Language | Time Complexity | Space | Direct GitHub URL |
|-----------|----------|----------------|-------|-------------------|
| Fast I/O & Parsing | C++17 | O(N) | O(N) | [cpp/io_and_parsing.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/io_and_parsing.cpp) |
| Grid BFS (4-dir & 8-dir) | C++17 | O(R·C) | O(R·C) | [cpp/grid_bfs.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/grid_bfs.cpp) |
| Dijkstra's Algorithm | C++17 | O((V+E) log V) | O(V+E) | [cpp/dijkstra.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/dijkstra.cpp) |
| 0-1 BFS | C++17 | O(V+E) | O(V) | [cpp/zero_one_bfs.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/zero_one_bfs.cpp) |
| Disjoint Set Union | C++17 | O(α(N)) | O(N) | [cpp/dsu.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/dsu.cpp) |
| Topological Sort (Kahn's) | C++17 | O(V+E) | O(V+E) | [cpp/topo_sort.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/topo_sort.cpp) |
| Intervals & Sweep Line | C++17 | O(N log N) | O(N) | [cpp/intervals_sweep.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/intervals_sweep.cpp) |
| Binary Search on Answer | C++17 | O(log N · P) | O(1) | [cpp/binary_search_answer.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/binary_search_answer.cpp) |
| 2D Prefix Sum | C++17 | O(RC) build / O(1) query | O(RC) | [cpp/prefix_sum_2d.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/prefix_sum_2d.cpp) |
| Number Theory (modPow, Sieve, nCr) | C++17 | O(N log log N) sieve | O(N) | [cpp/number_theory.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/number_theory.cpp) |
| Fenwick Tree (BIT) | C++17 | O(log N) | O(N) | [cpp/fenwick_tree.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/fenwick_tree.cpp) |
| Fast I/O & Parsing | Python 3 | O(N) | O(N) | [python/io_and_parsing.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/io_and_parsing.py) |
| Grid BFS (4-dir & 8-dir) | Python 3 | O(R·C) | O(R·C) | [python/grid_bfs.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/grid_bfs.py) |
| Dijkstra's Algorithm | Python 3 | O((V+E) log V) | O(V+E) | [python/dijkstra.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/dijkstra.py) |
| Disjoint Set Union | Python 3 | O(α(N)) | O(N) | [python/dsu.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/dsu.py) |
| Intervals & Sweep Line | Python 3 | O(N log N) | O(N) | [python/intervals_sweep.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/intervals_sweep.py) |
| Number Theory (modPow, Sieve, nCr) | Python 3 | O(N log log N) sieve | O(N) | [python/number_theory.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/number_theory.py) |

---

## 📁 Repository Structure

```
codevita-templates/
├── cpp/
│   ├── io_and_parsing.cpp        # Fast I/O, split(), parseInts()
│   ├── grid_bfs.cpp              # 4-dir/8-dir grid BFS, multi-source
│   ├── dijkstra.cpp              # Dijkstra O((V+E) log V) with path tracking
│   ├── zero_one_bfs.cpp          # Deque-based 0-1 BFS
│   ├── dsu.cpp                   # Union-Find with path compression
│   ├── topo_sort.cpp             # Kahn's BFS topo sort + cycle detection
│   ├── intervals_sweep.cpp       # Interval merger + sweep-line overlap counter
│   ├── binary_search_answer.cpp  # firstTrue / lastTrue binary search helpers
│   ├── prefix_sum_2d.cpp         # 2D prefix sum with O(1) range queries
│   ├── number_theory.cpp         # modPow, modInv, Sieve, nCr % MOD
│   └── fenwick_tree.cpp          # 1-indexed BIT, point update + range sum
└── python/
    ├── io_and_parsing.py         # sys.stdin token reader, split_delim, parse_ints
    ├── grid_bfs.py               # 4-dir/8-dir grid BFS, multi-source, path reconstruct
    ├── dijkstra.py               # heapq Dijkstra with path reconstruction
    ├── dsu.py                    # DSU class with path compression + union by size
    ├── intervals_sweep.py        # Interval merger + sweep-line overlap counter
    └── number_theory.py          # mod_pow, mod_inv, sieve, Combinatorics class
```

---

## 🚀 Usage in CodeVita

### C++17

Each `.cpp` file is a **drop-in include** — no `main()`, no monolithic header. Copy-paste the functions you need directly into your submission, or `#include` the file.

```cpp
// Example: Dijkstra + DSU in one contest file
#include "cpp/dijkstra.cpp"
#include "cpp/dsu.cpp"

int main() {
    // ... your solution
}
```

### Python 3

Each `.py` file is a **standalone module** with type hints. Copy the class/function you need into your submission.

```python
# Example: Grid BFS + DSU
from grid_bfs import grid_bfs, DIRS4
from dsu import DSU

# ... your solution
```

---

## 📌 CodeVita URL Attribution Rules

> [!NOTE]
> When submitting solutions that reference external boilerplate, CodeVita requires the **exact public GitHub URL** in the format:
> ```
> https://github.com/jasonjose007/codevita-templates/blob/main/<filepath>
> ```
> Examples:
> - `https://github.com/jasonjose007/codevita-templates/blob/main/cpp/dijkstra.cpp`
> - `https://github.com/jasonjose007/codevita-templates/blob/main/python/dsu.py`
>
> **Never combine multiple algorithms into one file** — keep each algorithm at its own standalone URL so reviewers can verify which code you are attributing.

---

## ✅ Code Quality Guarantees

| Property | Detail |
|----------|--------|
| **Self-contained** | Standard headers only (`<vector>`, `<queue>`, `<algorithm>`, etc.) — no `bits/stdc++.h` |
| **No `main()`** | Clean drop-in functions/structs — include anywhere without conflicts |
| **Overflow-safe** | `long long` throughout; `INF = 4e18`; `lo + (hi-lo)/2` binary search |
| **Edge-case tested** | Empty inputs, single nodes, disconnected graphs, cycles, boundary overlaps |
| **Style** | `camelCase` in C++, `snake_case` with type hints in Python |
| **Complexity annotated** | Every file has a 2-line header with time & space complexity |

---

## 🛠️ Local Compilation

```bash
# C++17 (strict warnings as errors)
g++ -std=c++17 -Wall -Wextra -Werror -O2 your_solution.cpp -o solution

# Python 3
python3 your_solution.py
```

---

*Templates verified against tricky edge cases: empty inputs, disconnected graphs, cycles, boundary overlaps, and large `long long` values.*
