#include "dijkstra.h"

#include <climits>

bool dijkstraShortestPath(const Graph& g, int srcId, int tgtId, int* outPath,
                          int maxOut, int& outPathLen, int& outCost) {
  outPathLen = 0;
  outCost = -1;

  int srcIdx = idToIndex(g, srcId);
  int tgtIdx = idToIndex(g, tgtId);
  if (srcIdx < 0 || tgtIdx < 0) {
    return false;
  }

  int* dist = new int[g.n];
  bool* visited = new bool[g.n];
  int* parent = new int[g.n];

  for (int i = 0; i < g.n; i++) {
    dist[i] = INT_MAX;
    visited[i] = false;
    parent[i] = -1;
  }
  dist[srcIdx] = 0;

  // O(V^2) selection of smallest unvisited vertex each round (no heap).
  for (int round = 0; round < g.n; round++) {
    int u = -1;
    int best = INT_MAX;
    for (int i = 0; i < g.n; i++) {
      if (!visited[i] && dist[i] < best) {
        best = dist[i];
        u = i;
      }
    }
    if (u == -1 || u == tgtIdx) {
      break;
    }
    visited[u] = true;

    for (AdjNode* cur = g.adj[u]; cur != nullptr; cur = cur->next) {
      int v = cur->to;
      if (!visited[v] && cur->weight > 0) {
        int cand = dist[u] + cur->weight;
        if (cand < dist[v]) {
          dist[v] = cand;
          parent[v] = u;
        }
      }
    }
  }

  bool reachable = (dist[tgtIdx] != INT_MAX);
  if (reachable) {
    outCost = dist[tgtIdx];
    (void)outPath;
    (void)maxOut;
    (void)parent;
  }

  delete[] dist;
  delete[] visited;
  delete[] parent;
  return reachable;
}
