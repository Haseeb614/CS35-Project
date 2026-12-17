#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

#include "feature.h"
#include "graph.h"
#include "hash.h"
#include "list.h"
#include "loader.h"
#include "test_utils.h"
#include "validator.h"

using namespace std;

int countRows(const char* path) {
    ifstream file(path);
    string line;
    int n = 0;
    while (getline(file, line)) {
        if (!line.empty() && line != "\r") n++;
    }
    return n - 1;
}

bool readTop5(int top[5]) {
    ifstream file("data/expected.txt");
    string line;
    while (getline(file, line)) {
        if (line.find("TOP5_CANONICAL:") != string::npos) {
            for (int i = 0; i < 5; i++) {
                if (!getline(file, line)) return false;
                top[i] = atoi(line.c_str());
            }
            return true;
        }
    }
    return false;
}

bool readBfs26Expected(int expectedIds[9], int& expectedCount) {
    ifstream file("data/expected.txt");
    string line;
    expectedCount = 0;
    while (getline(file, line)) {
        if (line.find("BFS_FROM_26:") != string::npos) {
            while (getline(file, line)) {
                if (line.rfind("ids=", 0) == 0) {
                    string rest = line.substr(4);
                    stringstream ss(rest);
                    string tok;
                    while (getline(ss, tok, ',') && expectedCount < 9) {
                        expectedIds[expectedCount++] = atoi(tok.c_str());
                    }
                    return expectedCount == 9;
                }
            }
        }
    }
    return false;
}

bool containsInt(const int* arr, int n, int val) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == val) return true;
    }
    return false;
}

int main() {
    PaperList* list = list_create();

    // Step 1: Load real dataset
    int rows = countRows("data/records.csv");
    int loaded = loadRecords("data/records.csv", list);
    CHECK(rows > 0, "records.csv has data rows");
    CHECK(loaded == rows, "every row of records.csv was loaded");
    CHECK(list_size(list) == rows, "list size matches the number of rows");

    // Step 2: Validate edges
    CHECK(checkEdgesFile("data/edges.csv", list) == 0, "edges.csv has no invalid edges");

    // Step 3: Build hash index and verify every record & sampled IDs match list_find
    HashTable table;
    hashInit(&table, rows * 2 + 1);
    int indexed = buildIndex(&table, list);
    CHECK(indexed == rows, "buildIndex indexed every loaded record");

    bool allMatch = true;
    for (PaperNode* cur = list_head(list); cur != nullptr; cur = cur->next) {
        PaperNode* h = hashFind(&table, cur->data.id);
        PaperNode* l = list_find(list, cur->data.id);
        if (h == nullptr || h != l ||
            h->data.citation_count != cur->data.citation_count ||
            strcmp(h->data.title, cur->data.title) != 0) {
            allMatch = false;
        }
    }
    CHECK(allMatch, "hashFind matches list_find for every record in PaperList");

    bool sampledMatch = true;
    for (int id = 5; id <= rows; id += 5) {
        if (hashFind(&table, id) != list_find(list, id)) {
            sampledMatch = false;
        }
    }
    CHECK(sampledMatch, "hashFind matches list_find for every 5th sampled ID");

    // Step 4: Build graph and verify BFS reachable set from paper 26 against expected.txt
    Graph g = buildGraph(list, "data/edges.csv", &table);
    CHECK(g.n == rows, "graph vertex count matches loaded papers");

    int expectedBfs[9];
    int expectedBfsCount = 0;
    CHECK(readBfs26Expected(expectedBfs, expectedBfsCount), "read BFS_FROM_26 from expected.txt");

    int bfsOrder[64];
    int bfsVisited = bfs(g, 26, bfsOrder, 64, false);
    CHECK(bfsVisited - 1 == expectedBfsCount, "BFS from 26 reachable count matches expected.txt (9)");

    bool bfsSetMatches = (bfsVisited - 1 == expectedBfsCount);
    for (int i = 0; i < expectedBfsCount && bfsSetMatches; i++) {
        if (!containsInt(bfsOrder + 1, bfsVisited - 1, expectedBfs[i])) {
            bfsSetMatches = false;
        }
    }
    CHECK(bfsSetMatches, "BFS from 26 reachable set matches expected.txt");

    // Step 5: Smart feature Top-5 matches expected.txt
    int expected[5];
    CHECK(readTop5(expected), "read TOP5_CANONICAL from expected.txt");

    PaperHeap* heap = buildHeapFromList(list);
    for (int i = 0; i < 5; i++) {
        PaperNode* node = extractMax(heap);
        CHECK(node != nullptr && node->data.citation_count == expected[i],
              "top-5 rank matches expected.txt");
    }
    heapFree(heap);

    freeGraph(g);
    hashFree(&table);
    list_destroy(list);
    TEST_SUMMARY();
}
