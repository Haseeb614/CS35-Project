# Contribution Statement — Ahsan (Role D: Graph & Data)

I was responsible for **Datasets and Component 3 (Graph, Queue/Stack & BFS/DFS)** on branch `d-graph`:
- Created the sample, primary, and cyclic datasets (`data/records_sample.csv`, `data/edges_sample.csv`, `data/records.csv`, `data/edges.csv`, `data/cyclic_records.csv`, `data/cyclic.csv`) and hand-computed the expected Top-5, BFS, DFS, and cyclic answers in `data/expected.txt`.
- Implemented the hand-built linked `Queue` (`src/queue.h`) and `Stack` (`src/stack.h`) with zero STL containers.
- Implemented the directed weighted adjacency-list `Graph` (`AdjNode`, `Graph`, `addEdge`, `idToIndex`, `buildGraph`, `bfs`, `dfs`, `countEdges`, `printGraph`, `freeGraph`) in `src/graph.h` and `src/graph.cpp`, using `HashTable` (`hashFind`) for fast endpoint lookup and `bool* visited` to prevent infinite loops on cycles.
- Wrote 35 unit test assertions in `tests/test_graph.cpp` covering `Queue`, `Stack`, `buildGraph`, `bfs`, `dfs`, and `data/cyclic.csv`, and authored the Component 3 complexity and adjacency-list vs. adjacency-matrix trade-offs in `report/complexity.md`.
