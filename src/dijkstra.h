#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include "graph.h"

// Optional Week 17 Bonus: Dijkstra shortest-weight path in O(V^2) using
// plain arrays (dist[], visited[], parent[]) with no heap and no STL containers.
// Writes the path of paper IDs (srcId -> ... -> tgtId) into outPath (up to
// maxOut) and sets outPathLen and outCost. Returns true if reachable.
bool dijkstraShortestPath(const Graph& g, int srcId, int tgtId, int* outPath,
                          int maxOut, int& outPathLen, int& outCost);

#endif  // DIJKSTRA_H
