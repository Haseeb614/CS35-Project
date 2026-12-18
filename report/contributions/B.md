# Contribution Statement — Aarish (Role B: Validation & Lookup)

I was responsible for **Dataset Validation and Component 2 (Hash Table & Empirical Timing)** on branch `b-hash`:
- Defined the CSV schema and validation rules in `docs/file_format.md`.
- Implemented `isDuplicate`, `edgeIsValid`, and `checkEdgesFile` in `src/validator.h` and `src/validator.cpp` to reject duplicate paper IDs, self-citations, out-of-range weights (`[1, 10]`), and edges referencing non-existent papers, plus invalid test datasets (`data/bad_duplicate.csv`, `data/bad_edge.csv`) and 40 unit test assertions in `tests/test_validator.cpp`.
- Implemented the chained hash table (`HashNode`, `HashTable`, `hashInit`, `hashInsert`, `hashFind`, `buildIndex`, `hashFree`) in `src/hash.h` and `src/hash.cpp` storing `PaperNode*` pointers directly into the shared `PaperList` without copying records.
- Wrote 24 unit test assertions in `tests/test_hash.cpp` (including the forced collision test on table capacity 10 with IDs `5, 15, 25`), built the `<chrono>` empirical benchmark in `tools/timing.cpp` across 5 dataset sizes (`100` to `10,000`), and authored the Component 2 complexity analysis and timing comparison in `report/complexity.md`.
