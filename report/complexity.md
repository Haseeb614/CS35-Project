# Complexity Analysis

## Component 2: Hash Table (Separate Chaining)

### Overview
The hash table provides fast paper lookup by `id` without copying `Paper` records. Each `HashNode` stores the paper's `id` and a `PaperNode*` pointer into the main `PaperList`. Collisions are resolved using **separate chaining**, where each bucket in `buckets` points to a singly linked list of `HashNode` entries.

- **Hash Function:** `index = id % capacity` (handling non-negative IDs, with `capacity` as the number of buckets).
- **Load Factor:** $\alpha = \frac{n}{m}$, where $n$ is the number of stored papers (`size`) and $m$ is the number of buckets (`capacity`).

### Time Complexity

| Operation | Best / Average Case | Worst Case | Explanation |
|---|---|---|---|
| `hashInsert` | $O(1)$ | $O(n)$ (or $O(1)$ without duplicate check) | Computing `id % capacity` takes $O(1)$. Prepending to the bucket head is $O(1)$. If checking the bucket chain to prevent duplicate keys, average case is $O(1 + \alpha) = O(1)$ and worst case is $O(n)$ when all keys collide in one bucket. |
| `hashFind` | $O(1)$ | $O(n)$ | Computing the bucket index takes $O(1)$. With uniform distribution and $\alpha = O(1)$, only a constant number of nodes are checked on average. In the worst case, all $n$ keys map to the same bucket (e.g., all IDs share the same remainder mod `capacity`), degrading lookup to a linear scan of length $n$. |
| `hashInit` | $O(m)$ | $O(m)$ | Allocates the `buckets` array of size $m$ (`capacity`) and initializes every pointer to `nullptr`. |
| `hashFree` | $O(m + n)$ | $O(m + n)$ | Visits each of the $m$ buckets and frees all $n$ `HashNode` entries before deleting the `buckets` array. |

### Space Complexity
- **$O(m + n)$:** $m$ pointers for the `buckets` array plus $n$ `HashNode` structs (each holding an `int id`, a `PaperNode*`, and a `HashNode* next` pointer).
