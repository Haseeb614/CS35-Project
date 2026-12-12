# Complexity Analysis – CS35 Citation Network Project

## Component 1: Linked List (Nouman – A)

### Data Structure: Singly Linked List vs Dynamic Array

| Operation   | Linked List | Dynamic Array |
|-------------|-------------|---------------|
| Insert Head | O(1)        | O(n) shift    |
| Insert Tail | O(n)        | O(1) amortised |
| Find by ID  | O(n)        | O(n) unsorted  |
| Remove      | O(n)        | O(n) shift     |
| Memory      | n × (node + ptr) overhead | Contiguous, cache-friendly |

**Trade-offs:**
- The linked list gives O(1) prepend, which is ideal for streaming/loading records one by one.
- Dynamic arrays have better cache locality (sequential memory), making linear scans faster in practice due to CPU prefetching.
- For this dataset (40–10,000 records), the linked list is sufficient; the difference becomes significant only at very large scales (millions of records) where memory layout matters.

---

## Component 2: Hash Table (Aarish – B)

### Hash Function: `id % size` with Chaining

| Operation  | Best Case | Worst Case |
|------------|-----------|------------|
| hashInsert | O(1)      | O(n) all keys in one bucket |
| hashFind   | O(1)      | O(n) all keys in one bucket |
| hashFree   | O(n + size) | O(n + size) |

**Analysis:**
- With a good distribution and load factor α = n/size < 1, expected O(1) for insert and find.
- Worst case occurs when all IDs hash to the same bucket (e.g., all multiples of `size`).
- Chaining avoids primary clustering but adds pointer overhead per node.

---

## Component 3: Graph BFS / DFS (Ahsan – D)

### Adjacency List BFS and DFS

| Operation  | Time      | Space     |
|------------|-----------|-----------|
| buildGraph | O(V + E)  | O(V + E)  |
| BFS        | O(V + E)  | O(V) visited array + queue |
| DFS        | O(V + E)  | O(V) visited array + stack/recursion |

**Trade-offs:**
- Adjacency list is memory-efficient for sparse graphs (E << V²), which is typical in citation networks.
- BFS finds shortest-hop paths; DFS finds reachability and detects cycles.
- Hand-built queue/stack avoids STL but requires careful memory management.

---

## Component 4: Smart Feature – Max-Heap vs Merge Sort (Khizar – C)

> **Week 14 update:** Bug-free pass completed. All 61 test cases pass under `-Wall -std=c++11`.
> Trade-off analysis below is complete for the final submission.

### Max-Heap (Primary Track)

The max-heap stores pointers to `PaperNode` objects (no deep copies). The heap property is maintained on `citation_count`.

| Operation         | Time Complexity       | Notes |
|-------------------|-----------------------|-------|
| heapInsert        | O(log n)              | siftUp traverses at most log₂ n levels |
| extractMax        | O(log n)              | siftDown traverses at most log₂ n levels |
| buildHeapFromList | O(n log n)            | n insertions × O(log n) each |
| topK(k)           | O(n log n + k log n)  | Build + k extractions = O((n+k) log n) |

**Space:** O(n) for the pointer array inside the heap (no copies of Paper structs).

### Merge Sort (Secondary / Verification Track)

Merge sort on a pointer array (`PaperNode**`) of size n:

| Operation   | Time Complexity | Notes |
|-------------|-----------------|-------|
| mergeSort   | O(n log n)      | Stable; always O(n log n) regardless of input order |
| Print top-k | O(1)            | Access first k elements of sorted array |
| Total       | O(n log n)      | Plus O(n) temporary array |

**Space:** O(n) for the temporary merge buffer.

### Trade-off: Max-Heap vs Merge Sort

| Criterion           | Max-Heap              | Merge Sort            |
|---------------------|-----------------------|-----------------------|
| Time for top-k      | O((n+k) log n)        | O(n log n) always     |
| Space               | O(n) pointer array    | O(n) temp array       |
| Stability (ties)    | Not stable            | Stable (preserves insertion order on ties) |
| Partial extraction  | Yes – stop after k    | No – must sort all n  |
| In-place?           | No (pointer array)    | No (temp buffer)      |
| When to prefer heap | k << n (top-5 of 10,000) | k ≈ n, or stability needed |

**Decision:** For this project (top-5 from ~40 papers), the heap is preferred because it allows early stopping after k extractions. At very small n (< 20), both approaches are negligibly different. The merge sort secondary track is kept as a cross-check for correctness and stable tie-breaking.

### AVL Tree Alternative (not implemented – discussed)

An AVL tree would give O(log n) insert and O(log n) ordered traversal to the kth element, but requires complex rotation logic (double rotations, balance factors). For read-heavy top-k queries from a static loaded list, the heap is simpler, equally efficient, and uses less code.

**Conclusion:** Max-Heap is the right choice for this component.

---

*All complexities verified against the hand-built implementations in `src/feature.cpp`.*
*Week 14: verified zero warnings, all 61 tests pass, no memory leaks in manual review.*
