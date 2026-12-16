#include "graph.h"

#include <cctype>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <new>
#include <sstream>
#include <string>

#include "queue.h"
#include "validator.h"

namespace {

// Lightweight chained id -> graph index map used inside buildGraph for O(1)
// index resolution without modifying HashNode or duplicating Paper records.
struct IdIdxNode {
  int id;
  int index;
  IdIdxNode* next;
};

struct IdIdxMap {
  IdIdxNode** buckets;
  int capacity;
};

void idMapInit(IdIdxMap& map, int capacity) {
  map.capacity = (capacity > 0) ? capacity : 1;
  map.buckets = new (std::nothrow) IdIdxNode*[map.capacity];
  if (map.buckets == nullptr) {
    map.capacity = 0;
    return;
  }
  for (int i = 0; i < map.capacity; i++) {
    map.buckets[i] = nullptr;
  }
}

void idMapInsert(IdIdxMap& map, int id, int index) {
  if (map.buckets == nullptr || map.capacity <= 0) {
    return;
  }
  int b = id % map.capacity;
  if (b < 0) b += map.capacity;
  IdIdxNode* node = new (std::nothrow) IdIdxNode;
  if (node == nullptr) {
    return;
  }
  node->id = id;
  node->index = index;
  node->next = map.buckets[b];
  map.buckets[b] = node;
}

int idMapFind(const IdIdxMap& map, int id) {
  if (map.buckets == nullptr || map.capacity <= 0) {
    return -1;
  }
  int b = id % map.capacity;
  if (b < 0) b += map.capacity;
  for (IdIdxNode* cur = map.buckets[b]; cur != nullptr; cur = cur->next) {
    if (cur->id == id) {
      return cur->index;
    }
  }
  return -1;
}

void idMapFree(IdIdxMap& map) {
  if (map.buckets == nullptr) {
    return;
  }
  for (int i = 0; i < map.capacity; i++) {
    IdIdxNode* cur = map.buckets[i];
    while (cur != nullptr) {
      IdIdxNode* next = cur->next;
      delete cur;
      cur = next;
    }
  }
  delete[] map.buckets;
  map.buckets = nullptr;
  map.capacity = 0;
}

void trimStr(std::string& s) {
  std::size_t start = s.find_first_not_of(" \t\r\n");
  if (start == std::string::npos) {
    s.clear();
    return;
  }
  std::size_t end = s.find_last_not_of(" \t\r\n");
  s = s.substr(start, end - start + 1);
}

void dfsHelper(const Graph& g, int u, bool* visited, int* outVisitedOrder,
               int maxOut, int& count) {
  visited[u] = true;
  if (outVisitedOrder != nullptr && count < maxOut) {
    outVisitedOrder[count] = g.ids[u];
  }
  count++;

  for (AdjNode* cur = g.adj[u]; cur != nullptr; cur = cur->next) {
    if (!visited[cur->to]) {
      dfsHelper(g, cur->to, visited, outVisitedOrder, maxOut, count);
    }
  }
}

}  // namespace

void addEdge(Graph& g, int from, int to, int weight) {
  if (g.adj == nullptr || from < 0 || from >= g.n || to < 0 || to >= g.n) {
    return;
  }
  AdjNode* node = new (std::nothrow) AdjNode;
  if (node == nullptr) {
    return;
  }
  node->to = to;
  node->weight = weight;
  node->next = nullptr;

  if (g.adj[from] == nullptr) {
    g.adj[from] = node;
    return;
  }
  AdjNode* cur = g.adj[from];
  while (cur->next != nullptr) {
    cur = cur->next;
  }
  cur->next = node;
}

int idToIndex(const Graph& g, int id) {
  if (g.ids == nullptr) {
    return -1;
  }
  for (int i = 0; i < g.n; i++) {
    if (g.ids[i] == id) {
      return i;
    }
  }
  return -1;
}

Graph buildGraph(PaperList* list, const char* edgesFile,
                 const HashTable* index) {
  Graph g;
  g.n = 0;
  g.adj = nullptr;
  g.ids = nullptr;

  if (list == nullptr || edgesFile == nullptr) {
    return g;
  }

  int n = 0;
  PaperNode** nodes = toPointerArray(list, n);
  g.n = n;
  if (n <= 0 || nodes == nullptr) {
    delete[] nodes;
    g.n = 0;
    return g;
  }

  g.adj = new (std::nothrow) AdjNode*[n];
  g.ids = new (std::nothrow) int[n];
  if (g.adj == nullptr || g.ids == nullptr) {
    delete[] g.adj;
    delete[] g.ids;
    delete[] nodes;
    g.adj = nullptr;
    g.ids = nullptr;
    g.n = 0;
    return g;
  }

  IdIdxMap idMap;
  idMapInit(idMap, n * 2 + 1);
  for (int i = 0; i < n; i++) {
    g.adj[i] = nullptr;
    g.ids[i] = nodes[i]->data.id;
    idMapInsert(idMap, nodes[i]->data.id, i);
  }
  delete[] nodes;

  std::ifstream in(edgesFile);
  if (!in.is_open()) {
    std::cout << "buildGraph: cannot open " << edgesFile << std::endl;
    idMapFree(idMap);
    return g;
  }

  std::string line;
  bool firstLine = true;
  while (std::getline(in, line)) {
    trimStr(line);
    if (line.empty()) {
      continue;
    }
    if (firstLine) {
      firstLine = false;
      if (line.find("source_id") != std::string::npos ||
          !std::isdigit(static_cast<unsigned char>(line[0]))) {
        continue;
      }
    }

    std::stringstream ss(line);
    std::string srcStr, tgtStr, weightStr, extra;
    if (!std::getline(ss, srcStr, ',') || !std::getline(ss, tgtStr, ',') ||
        !std::getline(ss, weightStr, ',') || std::getline(ss, extra, ',')) {
      std::cout << "buildGraph: skipped bad row: " << line << std::endl;
      continue;
    }

    trimStr(srcStr);
    trimStr(tgtStr);
    trimStr(weightStr);

    int src = 0, tgt = 0, weight = 0;
    try {
      std::size_t p1 = 0, p2 = 0, p3 = 0;
      src = std::stoi(srcStr, &p1);
      tgt = std::stoi(tgtStr, &p2);
      weight = std::stoi(weightStr, &p3);
      if (p1 != srcStr.size() || p2 != tgtStr.size() ||
          p3 != weightStr.size()) {
        std::cout << "buildGraph: skipped non-numeric row: " << line
                  << std::endl;
        continue;
      }
    } catch (...) {
      std::cout << "buildGraph: skipped bad row: " << line << std::endl;
      continue;
    }

    if (src <= 0 || tgt <= 0 || src == tgt || weight < 1 || weight > 10) {
      std::cout << "buildGraph: skipped invalid edge " << src << " -> " << tgt
                << " (weight=" << weight << ")" << std::endl;
      continue;
    }

    // Use O(1) hashFind when HashTable index is available; fallback to validator.
    bool validEndpoints = false;
    if (index != nullptr) {
      validEndpoints =
          (hashFind(index, src) != nullptr && hashFind(index, tgt) != nullptr);
    } else {
      validEndpoints = edgeIsValid(list, src, tgt);
    }
    if (!validEndpoints) {
      std::cout << "buildGraph: skipped missing endpoint " << src << " -> "
                << tgt << std::endl;
      continue;
    }

    int from = idMapFind(idMap, src);
    int to = idMapFind(idMap, tgt);
    if (from == -1 || to == -1) {
      continue;
    }
    addEdge(g, from, to, weight);
  }

  idMapFree(idMap);
  return g;
}

int bfs(const Graph& g, int startId, int* outVisitedOrder, int maxOut,
        bool printResult) {
  int startIdx = idToIndex(g, startId);
  if (startIdx < 0 || g.n <= 0) {
    return 0;
  }

  bool* visited = new (std::nothrow) bool[g.n];
  if (visited == nullptr) {
    return 0;
  }
  for (int i = 0; i < g.n; i++) {
    visited[i] = false;
  }

  Queue q;
  queueInit(q);
  visited[startIdx] = true;
  enqueue(q, startIdx);

  int count = 0;
  while (!isEmpty(q)) {
    int u = dequeue(q);
    if (outVisitedOrder != nullptr && count < maxOut) {
      outVisitedOrder[count] = g.ids[u];
    }
    count++;

    for (AdjNode* cur = g.adj[u]; cur != nullptr; cur = cur->next) {
      if (!visited[cur->to]) {
        visited[cur->to] = true;
        enqueue(q, cur->to);
      }
    }
  }

  if (printResult) {
    std::cout << "BFS from paper " << startId << " (" << (count - 1)
              << " reachable):";
    if (outVisitedOrder != nullptr) {
      int limit = (count < maxOut) ? count : maxOut;
      for (int i = 1; i < limit; i++) {
        std::cout << " " << outVisitedOrder[i];
      }
    }
    std::cout << std::endl;
  }

  queueFree(q);
  delete[] visited;
  return count;
}

int dfs(const Graph& g, int startId, int* outVisitedOrder, int maxOut,
        bool printResult) {
  int startIdx = idToIndex(g, startId);
  if (startIdx < 0 || g.n <= 0) {
    return 0;
  }

  bool* visited = new (std::nothrow) bool[g.n];
  if (visited == nullptr) {
    return 0;
  }
  for (int i = 0; i < g.n; i++) {
    visited[i] = false;
  }

  int count = 0;
  dfsHelper(g, startIdx, visited, outVisitedOrder, maxOut, count);

  if (printResult) {
    std::cout << "DFS from paper " << startId << " (" << (count - 1)
              << " reachable):";
    if (outVisitedOrder != nullptr) {
      int limit = (count < maxOut) ? count : maxOut;
      for (int i = 1; i < limit; i++) {
        std::cout << " " << outVisitedOrder[i];
      }
    }
    std::cout << std::endl;
  }

  delete[] visited;
  return count;
}

int countEdges(const Graph& g) {
  if (g.adj == nullptr) {
    return 0;
  }
  int total = 0;
  for (int i = 0; i < g.n; i++) {
    for (AdjNode* cur = g.adj[i]; cur != nullptr; cur = cur->next) {
      total++;
    }
  }
  return total;
}

void printGraph(const Graph& g) {
  if (g.adj == nullptr || g.ids == nullptr) {
    return;
  }
  for (int i = 0; i < g.n; i++) {
    std::cout << g.ids[i] << ":";
    for (AdjNode* cur = g.adj[i]; cur != nullptr; cur = cur->next) {
      std::cout << " " << g.ids[cur->to] << "(w" << cur->weight << ")";
    }
    std::cout << std::endl;
  }
}

void freeGraph(Graph& g) {
  if (g.adj != nullptr) {
    for (int i = 0; i < g.n; i++) {
      AdjNode* cur = g.adj[i];
      while (cur != nullptr) {
        AdjNode* next = cur->next;
        delete cur;
        cur = next;
      }
    }
    delete[] g.adj;
    g.adj = nullptr;
  }
  delete[] g.ids;
  g.ids = nullptr;
  g.n = 0;
}
