#include "dijkstra.h"
#include "graph.h"
#include "list.h"
#include "loader.h"
#include "test_utils.h"

void testSampleWeightedDiffersFromBfs() {
  PaperList* list = list_create();
  int loaded = loadRecords("data/records_sample.csv", list);
  CHECK(loaded == 20, "dijkstra sample: loaded 20 papers");

  Graph g = buildGraph(list, "data/edges_sample.csv");
  CHECK(g.n == 20 && countEdges(g) == 25,
        "dijkstra sample: 20 vertices and 25 edges");

  // BFS fewest-hop path 5 -> 2 is 1 hop (weight 7),
  // whereas Dijkstra cheapest-weight path is 5 -> 4 -> 2 (total weight 5).
  int path1[32];
  int len1 = 0;
  int cost1 = -1;
  CHECK(dijkstraShortestPath(g, 5, 2, path1, 32, len1, cost1),
        "dijkstra sample 5->2: path found");
  CHECK(cost1 == 5, "dijkstra sample 5->2: total weight is 5 (< BFS weight 7)");
  CHECK(len1 == 3 && path1[0] == 5 && path1[1] == 4 && path1[2] == 2,
        "dijkstra sample 5->2: route is 5 -> 4 -> 2 (differs from BFS 5 -> 2)");

  // BFS fewest-hop path 13 -> 2 is 13 -> 5 -> 2 (weight 10),
  // whereas Dijkstra cheapest-weight path is 13 -> 5 -> 4 -> 2 (weight 8).
  int path2[32];
  int len2 = 0;
  int cost2 = -1;
  CHECK(dijkstraShortestPath(g, 13, 2, path2, 32, len2, cost2),
        "dijkstra sample 13->2: path found");
  CHECK(cost2 == 8, "dijkstra sample 13->2: total weight is 8 (< BFS weight 10)");
  CHECK(len2 == 4 && path2[0] == 13 && path2[1] == 5 && path2[2] == 4 &&
            path2[3] == 2,
        "dijkstra sample 13->2: route is 13 -> 5 -> 4 -> 2");

  freeGraph(g);
  list_destroy(list);
}

void testMainDatasetAndEdgeCases() {
  PaperList* list = list_create();
  loadRecords("data/records.csv", list);
  Graph g = buildGraph(list, "data/edges.csv");

  int path[64];
  int len = 0;
  int cost = -1;
  CHECK(dijkstraShortestPath(g, 26, 26, path, 64, len, cost),
        "dijkstra same-node 26->26: succeeds");
  CHECK(cost == 0 && len == 1 && path[0] == 26,
        "dijkstra same-node 26->26: cost 0 and path {26}");

  CHECK(!dijkstraShortestPath(g, 1, 26, path, 64, len, cost),
        "dijkstra unreachable 1->26: returns false");
  CHECK(!dijkstraShortestPath(g, 9999, 1, path, 64, len, cost),
        "dijkstra unknown source 9999: returns false");

  freeGraph(g);
  list_destroy(list);
}

int main() {
  testSampleWeightedDiffersFromBfs();
  testMainDatasetAndEdgeCases();
  TEST_SUMMARY();
}
