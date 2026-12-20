# CS-250 Semester Project Report: Academic Citation Network (Domain B)

## 1. Domain & Dataset Choice
We selected **Domain B (Research Citation Network)**, where records represent academic papers (`id`, `title`, `year`, `citation_count`) and directed weighted edges represent citations (`source_id -> target_id` with relevance weight `1..10`).

- **Primary Dataset (`data/records.csv` & `data/edges.csv`):** 40 landmark CS/ML papers (1997–2023, non-negative citation counts) and 47 acyclic directed edges (weights `3..10`), large enough to exercise every structure while still small enough to verify Top-5 rankings and BFS/DFS reachability by hand in `data/expected.txt`.
- **Edge & Error Datasets:** `data/bad_duplicate.csv` (7 rows with 2 duplicate IDs), `data/bad_edge.csv` (7 edges with 5 deliberate failures: missing source, missing target, self-citation, weight `0`, weight `15`), and `data/cyclic_records.csv` + `data/cyclic.csv` (6 papers, 7 edges containing cycle `2 -> 4 -> 5 -> 2`).

---

## 2. System Architecture & Components (1–4)
All four components operate over **one shared in-memory `PaperList`** (`src/list.h`) without duplicating `Paper` structs or using any C++ STL containers (`std::vector`, `list`, `map`, `set`, `queue`, `stack`, `priority_queue`):

1. **Component 1 — Record Storage & Loader (`src/record.h`, `src/list.h/.cpp`, `src/loader.h/.cpp`):** Hand-built singly linked list (`PaperNode`, `PaperList`) with $O(1)$ prepend, `toPointerArray`, and CSV loader that skips headers and rejects duplicate/invalid records.
2. **Component 2 — Validation & Hash Index (`src/validator.h/.cpp`, `src/hash.h/.cpp`):** Validates duplicate IDs and edge endpoints/weights (`[1, 10]`), and indexes `PaperNode*` pointers in a chained `HashTable` (`id % capacity`) via `buildIndex` for $O(1)$ average lookup.
3. **Component 3 — Graph & Reachability (`src/graph.h/.cpp`, `src/queue.h`, `src/stack.h`):** Directed adjacency list (`AdjNode`, `Graph`) built in $O(V + E)$ using `hashFind`, with cycle-safe `bfs` (using `Queue` + `bool* visited`) and `dfs` (preorder + `bool* visited`).
4. **Component 4 — Smart Feature (`src/feature.h/.cpp`):** Max-Heap (`PaperHeap`) and secondary Merge Sort over `PaperNode*` pointers ranking papers by `citation_count` (`topK`, `runFeature`).

---

## 3. Trade-off Summary
Detailed Big-O / $\Omega$ / $\Theta$ bounds, justifications, alternative comparisons, and the 5-size empirical timing comparison (`100` to `10,000` records, showing up to `532.7x` speedup for `hashFind` over `list_find`) are documented in [report/complexity.md](complexity.md).

---

## 4. Testing Summary
All binaries compile cleanly under `g++ -Wall -Wextra -I src -I tests` with zero warnings and all test suites pass:
- **Component 1 (`tests/test_list.cpp`):** Tests creation, prepend, `list_find`, `list_remove`, `list_foreach`, `toPointerArray`, `list_clear`, title truncation, and null safety.
- **Component 2 (`tests/test_validator.cpp` & `tests/test_hash.cpp`):** 40/40 validator assertions (`isDuplicate`, `edgeIsValid`, `checkEdgesFile` on `bad_edge.csv`) and 24/24 hash assertions (insert/find, duplicate rejection, forced collision on capacity 10 with IDs `5, 15, 25`, missing IDs, `buildIndex` pointer sharing, `hashFree`).
- **Component 3 (`tests/test_graph.cpp`):** 35/35 assertions covering hand-built `Queue`/`Stack` (including 1,000-item stress test), `buildGraph` on `records.csv`/`edges.csv` (40 vertices, 47 edges) and `bad_edge.csv`, `bfs` and `dfs` from paper `26`, and cycle termination on `cyclic.csv`.
- **Component 4 (`tests/test_feature.cpp`):** 61/61 assertions covering Max-Heap, Merge Sort, `buildHeapFromList`, `topK`, and `runFeature`.
- **Required Edge Cases (`tests/test_edge_cases.cpp`):** 31/31 assertions covering all 5 required cases: (1) empty dataset, (2) single record, (3) duplicate ID rejected, (4) missing ID returning `nullptr`, and (5) forced hash-table collision (`5, 15, 25`).
- **End-to-End Integration (`tests/test_integration.cpp`):** 17/17 assertions verifying full load, edge validation, `buildIndex` + `hashFind` parity against `list_find` across all 40 records and every 5th sampled ID, `bfs` from paper `26` against `data/expected.txt`, and Top-5 ranking against `data/expected.txt`.

---

## 5. What Does Not Work / Known Limitations
- **Quoted CSV Titles:** `loadRecords` (`src/loader.cpp`) splits fields on `,` with `std::getline(..., ',')`, so paper titles containing unescaped commas are treated as malformed and skipped.
- **Fixed Hash Capacity:** `HashTable` (`src/hash.cpp`) does not automatically rehash when load factor grows; callers must pick an adequate initial `capacity` (e.g., `2 * n + 1`).
- **Graph Copy Semantics:** `Graph` (`src/graph.h`) holds raw owning pointers (`AdjNode** adj`, `int* ids`) without a custom copy constructor/assignment operator, so callers must manage a single instance and call `freeGraph`.
- **Windows Sanitizer / Makefile Shell:** `Makefile` `test`/`asan`/`clean` targets use POSIX shell syntax (`sh`, `grep`, `rm`), and MinGW-W64 `g++` on Windows does not include `libasan`/`libubsan`; ASan verification requires Linux, WSL, or GitHub Codespaces.

---

## 6. Attribution, Reused Code & AI-Tool Usage
- **Lab Code Reuse:** Components 1–4 were built starting from CS-250 lab structures (Lab 3 singly linked list, Lab 4/5 queue & stack, Lab 10 max-heap & merge sort, Lab 13 chained hash table, Lab 14 adjacency-list BFS/DFS) adapted to share the `Paper` / `PaperNode` / `PaperList` types.
- **Teammate Collaboration:** Roles followed the kickoff split in `docs/PLAN.md` (with Khizar also assisting Nouman's `loader.cpp` and Ahsan's `records.csv`/`edges.csv` updates during Weeks 12–13 integration).
- **AI Tool Usage:** AI assistance was used within course policy (§11) for syntax lookup, boilerplate, test-case structuring, and debugging/review; every member reviewed and can explain and live-modify their component in the viva.

---

## 7. Optional Bonus Work (Week 17 — Capped at <= +5 Marks)
- **Dijkstra Shortest Path (`src/dijkstra.h/.cpp`, `tests/test_dijkstra.cpp`):** Implemented on `bonus-dijkstra` branched from `final` using plain $O(V^2)$ arrays (`dist[]`, `visited[]`, `parent[]`, no heap, no STL containers). Verified on `data/records_sample.csv` + `data/edges_sample.csv`, where Dijkstra selects lower-weight multi-hop paths (`5 -> 4 -> 2`, weight `5` vs. BFS `5 -> 2`, weight `7`; and `13 -> 5 -> 4 -> 2`, weight `8` vs. BFS `13 -> 5 -> 2`, weight `10`).
