# Complexity Analysis – CS35 Citation Network Project

## Component 1: Linked List (Nouman – A)

### Core Operations & Asymptotic Bounds
| Operation | Best ($\Omega$) | Average / Tight ($\Theta$) | Worst ($O$) | Justification |
|---|---|---|---|---|
| `list_insert_front` | $\Omega(1)$ | $\Theta(1)$ | $O(1)$ | Allocates one `PaperNode` and updates `head` and `count` in constant pointer operations. |
| `list_find` | $\Omega(1)$ | $\Theta(n)$ | $O(n)$ | Best case matches at `head`, while average/worst case traverses up to $n$ nodes sequentially. |
| `list_remove` | $\Omega(1)$ | $\Theta(n)$ | $O(n)$ | Best case removes `head` immediately, while missing or tail elements require scanning $n$ nodes. |
| `list_size` | $\Omega(1)$ | $\Theta(1)$ | $O(1)$ | Returns the maintained `count` integer without traversing the list. |
| `toPointerArray` | $\Omega(n)$ | $\Theta(n)$ | $O(n)$ | Walks all $n$ nodes once to populate a `PaperNode*` array of length $n$. |

### Trade-offs: Singly Linked List vs. Dynamic Array
- **What we gain:** $O(1)$ insertion at the head without resizing or shifting elements, and stable `PaperNode*` addresses in memory so `HashTable`, `Graph`, and `PaperHeap` can store direct pointers to records.
- **What we give up:** $O(n)$ random/ID access, extra pointer overhead (`next`) per node, and poorer CPU cache locality than a contiguous dynamic array.

---

## Component 2: Hash Table (Aarish – B)

### Hash Function: `id % capacity` with Separate Chaining
| Operation | Best ($\Omega$) | Average | Worst ($O$) | Justification |
|---|---|---|---|---|
| `hashInit` | $\Omega(m)$ | $\Theta(m)$ | $O(m)$ | Allocates $m = \text{capacity}$ bucket pointers and initializes each to `nullptr`. |
| `hashInsert` | $\Omega(1)$ | $O(1 + \alpha)$ | $O(n)$ | Computes `id % capacity` in $O(1)$ and checks the bucket chain of expected length $\alpha = n / \text{capacity}$, which degrades to $O(n)$ if all $n$ keys collide in one bucket. |
| `hashFind` | $\Omega(1)$ | $O(1 + \alpha)$ | $O(n)$ | Jumps directly to bucket `id % capacity` in $O(1)$ and scans the chain, taking $O(1)$ expected time when $\alpha < 1$ and $O(n)$ if all keys hash to the same bucket. |
| `buildIndex` | $\Omega(n)$ | $\Theta(n)$ | $O(n^2)$ | Traverses $n$ list nodes and calls `hashInsert` once per node ($O(n)$ expected with $\text{capacity} = 2n + 1$, $O(n^2)$ if all keys collide). |
| `hashFree` | $\Omega(m + n)$ | $\Theta(m + n)$ | $O(m + n)$ | Visits all $m$ buckets and frees all $n$ `HashNode` entries before deleting `buckets`. |

### Trade-offs: Hash Table vs. Linear Scan vs. Balanced BST (AVL)
- **vs. Linked-List Linear Scan:** Hash lookup trades $O(m + n)$ extra pointer/bucket memory for $O(1)$ average lookup instead of $O(n)$ traversal, which becomes orders of magnitude faster as $n$ grows.
- **vs. Balanced BST / AVL Tree:** An AVL tree guarantees $O(\log n)$ worst-case lookup and supports sorted range queries without resizing, whereas chaining gives faster $O(1)$ expected lookup with much simpler code, at the cost of $O(n)$ worst-case collision chains and unordered storage.

### Empirical Timing Comparison: `list_find` vs. `hashFind` (`tools/timing.cpp`)
Measured wall-clock time for **1,000** lookups across 5 increasing synthetic datasets (`tools/gen_data.cpp`):

| Dataset Size ($N$) | Lookups | `list_find` ($\mu\text{s}$) | `hashFind` ($\mu\text{s}$) | Speedup |
|---:|---:|---:|---:|---:|
| 100 | 1000 | 106 | 10 | 10.6x |
| 500 | 1000 | 2357 | 19 | 124.1x |
| 1000 | 1000 | 3917 | 12 | 326.4x |
| 5000 | 1000 | 28851 | 56 | 515.2x |
| 10000 | 1000 | 41548 | 78 | 532.7x |

**Does it match our Big-O?** Yes. `list_find` grows roughly linearly with $N$ ($106\ \mu\text{s}$ at $N=100$ up to $41{,}548\ \mu\text{s}$ at $N=10{,}000$), matching $O(n)$. Meanwhile, `hashFind` remains in the tens of microseconds ($10\text{–}78\ \mu\text{s}$) across a $100\times$ increase in $N$, matching $O(1)$ average lookup (with minor growth at $N=5{,}000\text{–}10{,}000$ due to CPU cache capacity effects).

---

## Component 3: Graph, Queue/Stack & BFS/DFS (Ahsan – D)

### Core Operations & Asymptotic Bounds
| Operation | Best ($\Omega$) | Average / Tight ($\Theta$) | Worst ($O$) | Justification |
|---|---|---|---|---|
| `buildGraph` | $\Omega(V + E)$ | $\Theta(V + E)$ (with `hashFind`) | $O(V + E \cdot \text{deg}_{\max})$ | Allocates $V$ vertices, resolves edge IDs in $O(1)$ average via `hashFind` / `IdIdxMap`, and appends each of $E$ directed edges at the tail of its vertex list. |
| `bfs` | $\Omega(1)$ | $\Theta(V + E)$ | $O(V + E)$ | Visits each reachable vertex at most once (guarded by `bool* visited`) and inspects each outgoing edge once via `Queue`. |
| `dfs` | $\Omega(1)$ | $\Theta(V + E)$ | $O(V + E)$ | Recursively visits each reachable vertex once using `bool* visited`, preventing infinite loops on cycles. |
| `freeGraph` | $\Omega(V + E)$ | $\Theta(V + E)$ | $O(V + E)$ | Deletes every `AdjNode` across all $V$ adjacency lists plus `adj` and `ids` arrays. |

### Trade-offs: Adjacency List vs. Adjacency Matrix
- **What we gain:** $O(V + E)$ space instead of $O(V^2)$, which is ideal for sparse citation networks ($E \ll V^2$), and fast iteration over a paper's actual outgoing citations.
- **What we give up:** $O(\text{out-degree})$ edge-existence checks instead of $O(1)$ matrix lookup, and extra dynamic pointer allocations (`AdjNode`).

---

## Component 4: Smart Feature – Max-Heap vs. Merge Sort (Khizar – C)

### Max-Heap (Primary Track)
The max-heap stores `PaperNode*` pointers (no `Paper` copies) ordered by `citation_count`.

| Operation | Best ($\Omega$) | Average / Tight ($\Theta$) | Worst ($O$) | Justification |
|---|---|---|---|---|
| `heapInsert` | $\Omega(1)$ | $O(\log n)$ | $O(\log n)$ (or $O(n)$ on resize) | Sifts up at most $\lfloor \log_2 n \rfloor$ levels, with occasional $O(n)$ array doubling when capacity is full. |
| `extractMax` | $\Omega(1)$ | $\Theta(\log n)$ (non-empty) | $O(\log n)$ | Swaps root with last element and sifts down up to $\lfloor \log_2 n \rfloor$ levels. |
| `buildHeapFromList` | $\Omega(n)$ | $O(n \log n)$ | $O(n \log n)$ | Traverses $n$ list nodes and performs $n$ `heapInsert` calls. |
| `topK(k)` | $\Omega(n)$ | $O((n + k)\log n)$ | $O((n + k)\log n)$ | Builds the heap in $O(n \log n)$ and extracts the top $k$ elements in $O(k \log n)$. |

### Merge Sort (Secondary Track)
| Operation | Best ($\Omega$) | Tight ($\Theta$) | Worst ($O$) | Justification |
|---|---|---|---|---|
| `mergeSort` | $\Omega(n \log n)$ | $\Theta(n \log n)$ | $O(n \log n)$ | Always splits the pointer array in half and merges $n$ elements across $\log_2 n$ levels using an $O(n)$ temporary buffer. |

### Trade-offs: Max-Heap vs. Merge Sort vs. AVL Tree
- **Max-Heap vs. Merge Sort:** Max-Heap allows early stopping after $k$ extractions ($k \ll n$) and is easy to maintain dynamically, whereas Merge Sort always takes $\Theta(n \log n)$ time and $O(n)$ extra merge buffer, though Merge Sort is stable on tied citation counts.
- **Max-Heap vs. AVL Tree:** An AVL tree supports $O(\log n)$ ordered queries and dynamic updates, but requires complex single/double rotations and balance factors; for static top-$k$ reporting, a binary heap is simpler and faster in practice.
