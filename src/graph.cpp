#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include "graph.h"
#include "validator.h"   // B's edgeIsValid

void addEdge(Graph& g, int from, int to, int weight) {
    AdjNode* node = new AdjNode;
    node->to = to;
    node->weight = weight;
    node->next = NULL;

    if (g.adj[from] == NULL) {          // first edge of this paper
        g.adj[from] = node;
        return;
    }
    AdjNode* cur = g.adj[from];         // walk to the end of the list
    while (cur->next != NULL) {
        cur = cur->next;
    }
    cur->next = node;
}

int idToIndex(const Graph& g, int id) {
    for (int i = 0; i < g.n; i++) {
        if (g.ids[i] == id) {
            return i;
        }
    }
    return -1;
}

Graph buildGraph(LinkedList& list, const char* edgesFile) {
    Graph g;
    g.n = 0;
    g.adj = NULL;
    g.ids = NULL;

    // Index i of the graph = position i in the list.
    int n = 0;
    ListNode** nodes = toPointerArray(list, n);
    g.n = n;
    if (n > 0) {
        g.adj = new AdjNode*[n];
        g.ids = new int[n];
        for (int i = 0; i < n; i++) {
            g.adj[i] = NULL;
            g.ids[i] = nodes[i]->data.id;
        }
    }
    delete[] nodes;

    std::ifstream in(edgesFile);
    if (!in) {
        std::cout << "buildGraph: cannot open " << edgesFile << std::endl;
        return g;
    }

    std::string line;
    std::getline(in, line);             // skip the header row
    while (std::getline(in, line)) {
        if (line.empty() || line == "\r") {
            continue;
        }
        int src, tgt, weight;
        if (sscanf(line.c_str(), "%d,%d,%d", &src, &tgt, &weight) != 3) {
            std::cout << "buildGraph: skipped bad row: " << line << std::endl;
            continue;
        }
        if (!edgeIsValid(list, src, tgt)) {
            std::cout << "buildGraph: skipped invalid edge " << src
                      << " -> " << tgt << std::endl;
            continue;
        }
        int from = idToIndex(g, src);
        int to = idToIndex(g, tgt);
        if (from == -1 || to == -1) {   // should not happen after edgeIsValid
            continue;
        }
        addEdge(g, from, to, weight);
    }
    return g;
}

int countEdges(const Graph& g) {
    int total = 0;
    for (int i = 0; i < g.n; i++) {
        for (AdjNode* cur = g.adj[i]; cur != NULL; cur = cur->next) {
            total++;
        }
    }
    return total;
}

void printGraph(const Graph& g) {
    for (int i = 0; i < g.n; i++) {
        std::cout << g.ids[i] << ":";
        for (AdjNode* cur = g.adj[i]; cur != NULL; cur = cur->next) {
            std::cout << " " << g.ids[cur->to] << "(w" << cur->weight << ")";
        }
        std::cout << std::endl;
    }
}

void freeGraph(Graph& g) {
    for (int i = 0; i < g.n; i++) {
        AdjNode* cur = g.adj[i];
        while (cur != NULL) {
            AdjNode* next = cur->next;
            delete cur;
            cur = next;
        }
    }
    delete[] g.adj;
    delete[] g.ids;
    g.adj = NULL;
    g.ids = NULL;
    g.n = 0;
}
