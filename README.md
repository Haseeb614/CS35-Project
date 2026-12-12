# CS-250 Semester Project: Citation Network (Domain B)

A small C++ console program that loads research papers and their citations, stores and indexes them, and answers queries. Built for CS-250 Data Structures and Algorithms (BSAI-2K25-A, Fall 2026, SEECS, NUST).

- **Records:** papers (`id, title, year, citations`)
- **Edges:** directed, `source cites target`, with a weight from 1 to 10

## Team

| Role | Member | Owns | Branch |
|---|---|---|---|
| A | Nouman | Linked list | `a-list` |
| B | Aarish | Validation, hash table | `b-hash` |
| C | Khizar | Ranking feature (max-heap) | `c-feature` |
| D | Ahsan | Dataset, graph, BFS/DFS | `d-graph` |
| E | Haseeb | Tests, integration, report | `e-tests` |

## Components

| # | Component | Files |
|---|---|---|
| 1 | Record storage (linked list) and loader | `src/list.*`, `src/loader.*` |
| 2 | Fast lookup (hash table, chaining) and validation | `src/hash.*`, `src/validator.*` |
| 3 | Graph with BFS/DFS | `src/graph.*`, `src/queue.h`, `src/stack.h` |
| 4 | Ranking feature (max-heap, top-k) | `src/feature.*` |

`src/record.h` holds the shared `Paper` struct. `src/main.cpp` runs the whole workflow.

## Folder layout

```
src/      source code
tests/    one test file per component, plus edge cases and integration
data/     records.csv, edges.csv, test files, expected.txt (hand-computed answers)
docs/     plan, file formats, decisions
tools/    gen_data.cpp (make datasets), timing.cpp (hash vs list timing)
report/   report, complexity table, contribution statements
```

File formats are in `docs/file_format.md`. The week-by-week plan is in `docs/PLAN.md`.

## Build and run

Run every command from the project root, because the data paths are relative.

```
make          build the program (./main)
./main        load data, validate edges, print the top papers
make test     build and run every test file
make asan     same tests with -fsanitize=address,undefined
make clean    remove built files
```

Needs `g++`. The sanitizer build does not work on Windows MinGW, so use WSL, Linux or a Codespace for `make asan`.

## Coding conventions

- **Functions:** `camelCase` (`loadRecords`, `isDuplicate`). The linked list keeps its own `list_name` style (`list_insert_front`), so do not rename it.
- **Structs:** `PascalCase` (`Paper`, `PaperNode`). Struct fields use `snake_case` (`citation_count`).
- **Files:** lowercase, one `.h` and one `.cpp` per component. Header guards in `UPPER_CASE_H`.
- **Pointers:** raw pointers and manual memory. Every `new` has a matching `delete`.
- **No STL containers** in Components 1-4 (no `vector`, `list`, `queue`, `stack`, `map`, `set`, `priority_queue`). `std::string` and file/console I/O are fine.
- **Comments:** short, only where the code is not obvious.
- **Warnings:** code must compile with `-Wall` and show zero warnings, and run clean under `make asan`.

## Tests

Each test file uses `CHECK(condition, "message")` and ends with `TEST_SUMMARY()` from `tests/test_utils.h`. Each member writes the tests for their own code. Required: at least 3 unit tests per component, the 5 edge cases, and 1 integration test.

## Git workflow

1. Work on your own branch, never directly on `main`.
2. Before a session, update your branch with `main`.
3. Run `make test` and `make asan` before opening a pull request.
4. Open a PR into `main`. Reviewers: A to B, B to A, C to E, D to C, E to D.
5. After approval, merge and tell the team.
6. Only Haseeb (E) edits `Makefile`, `src/main.cpp` and `README.md`.
7. Tags mark the checkpoints: `checkpoint1`, `checkpoint2`, `checkpoint3`, `final`.

## Reused code and AI use

Any reused lab code, teammate code or AI-tool help is acknowledged in the report, as the course policy requires.
