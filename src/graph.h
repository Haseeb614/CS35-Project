#ifndef GRAPH_H
#define GRAPH_H

#include "hash.h"
#include "list.h"

// One entry in a paper's "who I cite" adjacency list.
struct AdjNode {
  int to;       // graph node index (0 .. g.n - 1)
  int weight;   // citation relevance weight (1 - 10)
  AdjNode* next;
};

// Directed weighted graph over the shared PaperList.
// adj[i] is the adjacency list for paper index i; ids[i] stores its paper id.
struct Graph {
  int n;
  AdjNode** adj;
  int* ids;
};

// Adds a directed edge from index 'from' to index 'to' (appends at tail to
// preserve CSV row order). Safe no-op on invalid indices or null adj.
void addEdge(Graph& g, int from, int to, int weight);

// Linearly resolves paper id -> graph index, or -1 if not found.
int idToIndex(const Graph& g, int id);

// Builds the directed graph from PaperList and edges CSV.
// Uses HashTable* index (when provided) for O(1) endpoint validation and
// O(V + E) graph construction; falls back to edgeIsValid if index is nullptr.
Graph buildGraph(PaperList* list, const char* edgesFile,
                 const HashTable* index = nullptr);

// Breadth-First Search from startId using Queue and bool* visited (cycle-safe).
// Optionally fills outVisitedOrder (up to maxOut) and prints reachable papers.
// Returns total visited count (including startId), or 0 if startId not found.
int bfs(const Graph& g, int startId, int* outVisitedOrder = nullptr,
        int maxOut = 0, bool printResult = true);

// Depth-First Search (preorder) from startId using bool* visited (cycle-safe).
// Optionally fills outVisitedOrder (up to maxOut) and prints reachable papers.
// Returns total visited count (including startId), or 0 if startId not found.
int dfs(const Graph& g, int startId, int* outVisitedOrder = nullptr,
        int maxOut = 0, bool printResult = true);

// Total number of directed edges in the graph.
int countEdges(const Graph& g);

// Prints every paper id and its outgoing cited papers.
void printGraph(const Graph& g);

// Frees all adjacency nodes, adj array, and ids array, resetting g.
void freeGraph(Graph& g);

#endif  // GRAPH_H
