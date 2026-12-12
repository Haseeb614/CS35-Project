#ifndef GRAPH_H
#define GRAPH_H

#include "list.h"   // A's LinkedList and ListNode

// One entry in a paper's "who I cite" list.
struct AdjNode {
    int to;          // index (not id) of the cited paper
    int weight;      // 1-10
    AdjNode* next;
};

// adj[i] is the start of paper i's list of cited papers.
// ids[i] is the paper id stored at index i (needed to print results).
struct Graph {
    int n;
    AdjNode** adj;
    int* ids;
};

// Add a directed edge from index 'from' to index 'to'.
// Appends at the END of the list, so neighbours stay in file order.
void addEdge(Graph& g, int from, int to, int weight);

// Index of the paper with this id, or -1 if it is not in the graph.
// Linear scan for now; switch to B's hashFind once the hash is merged.
int idToIndex(const Graph& g, int id);

// Build the graph: one node per record in the list, one directed edge per
// valid row of the edges file. Invalid edges are skipped and reported.
Graph buildGraph(LinkedList& list, const char* edgesFile);

// Total number of edges stored in the graph.
int countEdges(const Graph& g);

// Print every paper and the papers it cites (for debugging).
void printGraph(const Graph& g);

// Free all memory used by the graph.
void freeGraph(Graph& g);

#endif
