# CodeVita Templates 🏆

Battle-tested, contest-ready competitive programming template modules for **TCS CodeVita** (3-hour format), targeting **C++17** and **Python 3.9+**.

> [!IMPORTANT]
> When referencing external or boilerplate code in a CodeVita submission, you must paste the exact public GitHub `blob/main/<filepath>` URL(s) of the specific template file(s) referenced in that submission. Each file below is a focused, standalone topic module with its own direct URL.

---

## 📋 Quick Reference Table

| Topic Module | Language | Time Complexity | Space | Direct GitHub URL |
|--------------|----------|----------------|-------|-------------------|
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
| Fenwick Tree (BIT) | C++17 | O(N) build / O(log N) query | O(N) | [cpp/fenwick_tree.cpp](https://github.com/jasonjose007/codevita-templates/blob/main/cpp/fenwick_tree.cpp) |
| Fast I/O & Parsing | Python 3.9+ | O(N) | O(N) | [python/io_and_parsing.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/io_and_parsing.py) |
| Grid BFS (4-dir & 8-dir) | Python 3.9+ | O(R·C) | O(R·C) | [python/grid_bfs.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/grid_bfs.py) |
| Dijkstra's Algorithm | Python 3.9+ | O((V+E) log V) | O(V+E) | [python/dijkstra.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/dijkstra.py) |
| Disjoint Set Union | Python 3.9+ | O(α(N)) | O(N) | [python/dsu.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/dsu.py) |
| Intervals & Sweep Line | Python 3.9+ | O(N log N) | O(N) | [python/intervals_sweep.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/intervals_sweep.py) |
| Number Theory (modPow, Sieve, nCr) | Python 3.9+ | O(N log log N) sieve | O(N) | [python/number_theory.py](https://github.com/jasonjose007/codevita-templates/blob/main/python/number_theory.py) |

---

## 📁 Repository Structure

```
codevita-templates/
├── cpp/
│   ├── io_and_parsing.cpp        # Fast I/O, trim(), split(), parseInts()
│   ├── grid_bfs.cpp              # 4-dir/8-dir grid BFS, multi-source, path reconstruction
│   ├── dijkstra.cpp              # Dijkstra O((V+E) log V) with path tracking
│   ├── zero_one_bfs.cpp          # Deque-based 0-1 BFS (graph + grid)
│   ├── dsu.cpp                   # Union-Find with path halving & union by size
│   ├── topo_sort.cpp             # Kahn's BFS topo sort + cycle detection
│   ├── intervals_sweep.cpp       # Interval merger + sweep-line overlap counter
│   ├── binary_search_answer.cpp  # Overflow-safe firstTrue / lastTrue / isqrt
│   ├── prefix_sum_2d.cpp         # 2D prefix sum with O(1) range queries
│   ├── number_theory.cpp         # modPow, modInv, Sieve, Combinatorics (nCr % MOD)
│   └── fenwick_tree.cpp          # 1-indexed BIT, O(N) build, point update + range sum
└── python/
    ├── io_and_parsing.py         # sys.stdin token reader, split_delim, parse_ints
    ├── grid_bfs.py               # 4-dir/8-dir grid BFS, multi-source, path reconstruct
    ├── dijkstra.py               # heapq Dijkstra with path reconstruction
    ├── dsu.py                    # DSU class with path halving + union by size
    ├── intervals_sweep.py        # Interval merger + sweep-line overlap counter
    └── number_theory.py          # mod_pow, mod_inv, sieve, Combinatorics class
```

---

## 🚀 Usage in CodeVita

### C++17

Each `.cpp` file is a **self-contained topic module** with no `main()` and explicit standard headers (`<vector>`, `<queue>`, `<algorithm>`, etc. — no `<bits/stdc++.h>`). Copy the required module(s) into your submission and cite their exact `blob/main/...` URLs.

### Python 3.9+

Each `.py` file is a **standalone topic module** using Python 3.9+ type annotations (`list[...]`, `tuple[...]`). Copy the needed helpers/classes into your submission and cite their exact `blob/main/...` URLs.

---

## 📌 CodeVita URL Attribution Rules

> [!NOTE]
> During CodeVita submission, you must paste the **exact public GitHub URL(s)** of the specific template file(s) referenced in that submission:
> ```
> https://github.com/jasonjose007/codevita-templates/blob/main/<filepath>
> ```
> Examples:
> - `https://github.com/jasonjose007/codevita-templates/blob/main/cpp/dijkstra.cpp`
> - `https://github.com/jasonjose007/codevita-templates/blob/main/python/dsu.py`

---

## 🛠️ Local Compilation & Checks

```bash
# C++17 (strict warnings as errors + pedantic)
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -c cpp/*.cpp

# Python 3.9+
python3 -m py_compile python/*.py
```
