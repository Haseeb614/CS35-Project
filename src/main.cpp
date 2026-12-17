#include <iostream>

#include "feature.h"
#include "graph.h"
#include "hash.h"
#include "list.h"
#include "loader.h"
#include "validator.h"

using namespace std;

int main() {
  // 1. Load records into the shared linked list (Component 1)
  PaperList* list = list_create();
  int loaded = loadRecords("data/records.csv", list);
  if (loaded < 0) {
    cout << "Could not load records" << endl;
    list_destroy(list);
    return 1;
  }
  cout << "Loaded " << loaded << " papers" << endl;

  // 2. Validate citation edges (Component 2 - validation)
  int bad = checkEdgesFile("data/edges.csv", list);
  cout << "Invalid edges: " << bad << endl;

  // 3. Build hash index over the shared list (Component 2 - hash table)
  HashTable index;
  hashInit(&index, loaded * 2 + 1);
  int indexed = buildIndex(&index, list);
  cout << "Indexed " << indexed << " papers in hash table" << endl;

  const int sampledIds[5] = {5, 10, 15, 20, 26};
  bool parityOk = true;
  for (int i = 0; i < 5; i++) {
    if (hashFind(&index, sampledIds[i]) != list_find(list, sampledIds[i])) {
      parityOk = false;
    }
  }
  cout << "Hash vs List sampled-ID parity: " << (parityOk ? "OK" : "MISMATCH")
       << endl;

  // 4. Build directed graph and run reachability queries (Component 3)
  Graph g = buildGraph(list, "data/edges.csv", &index);
  cout << "Graph built: " << g.n << " vertices, " << countEdges(g) << " edges"
       << endl;

  int bfsOrder[64];
  bfs(g, 26, bfsOrder, 64, true);

  int dfsOrder[64];
  dfs(g, 26, dfsOrder, 64, true);

  // 5. Smart Feature: Top-k ranking by citations (Component 4)
  runFeature(list);

  // 6. Clean up all structures
  freeGraph(g);
  hashFree(&index);
  list_destroy(list);
  return 0;
}
