#include "dijkstra.h"

#include <climits>
#include <new>

bool dijkstraShortestPath(const Graph& g, int srcId, int tgtId, int* outPath,
                          int maxOut, int& outPathLen, int& outCost) {
  outPathLen = 0;
  outCost = -1;

  if (g.n <= 0 || g.adj == nullptr || g.ids == nullptr) {
    return false;
  }

  int srcIdx = idToIndex(g, srcId);
  int tgtIdx = idToIndex(g, tgtId);
  if (srcIdx < 0 || tgtIdx < 0) {
    return false;
  }

  int* dist = new (std::nothrow) int[g.n];
  bool* visited = new (std::nothrow) bool[g.n];
  int* parent = new (std::nothrow) int[g.n];
  if (dist == nullptr || visited == nullptr || parent == nullptr) {
    delete[] dist;
    delete[] visited;
    delete[] parent;
    return false;
  }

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
      if (!visited[v] && cur->weight > 0 && dist[u] <= INT_MAX - cur->weight) {
        int cand = dist[u] + cur->weight;
        if (cand < dist[v]) {
          dist[v] = cand;
          parent[v] = u;
        }
      }
    }
  }

  if (dist[tgtIdx] == INT_MAX) {
    delete[] dist;
    delete[] visited;
    delete[] parent;
    return false;
  }

  outCost = dist[tgtIdx];

  // Reconstruct reverse path into a temporary array, then copy forward.
  int* rev = new (std::nothrow) int[g.n];
  if (rev != nullptr) {
    int len = 0;
    for (int cur = tgtIdx; cur != -1 && len < g.n; cur = parent[cur]) {
      rev[len++] = g.ids[cur];
    }
    outPathLen = len;
    if (outPath != nullptr && maxOut > 0) {
      int limit = (len < maxOut) ? len : maxOut;
      for (int i = 0; i < limit; i++) {
        outPath[i] = rev[len - 1 - i];
      }
    }
    delete[] rev;
  }

  delete[] dist;
  delete[] visited;
  delete[] parent;
  return true;
}
