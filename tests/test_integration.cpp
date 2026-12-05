#include <cstdlib>
#include <fstream>
#include <string>
#include "test_utils.h"
#include "list.h"
#include "loader.h"
#include "validator.h"
#include "feature.h"
using namespace std;

// number of data rows in a csv file (all lines except the header)
int countRows(const char* path) {
    ifstream file(path);
    string line;
    int n = 0;
    while (getline(file, line)) {
        if (!line.empty() && line != "\r") n++;
    }
    return n - 1;
}

// reads the 5 numbers under TOP5_CANONICAL: in expected.txt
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

int main() {
    PaperList* list = list_create();

    // step 1: load the real dataset
    int rows = countRows("data/records.csv");
    int loaded = loadRecords("data/records.csv", list);
    CHECK(rows > 0, "records.csv has data rows");
    CHECK(loaded == rows, "every row of records.csv was loaded");
    CHECK(list_size(list) == rows, "list size matches the number of rows");

    // step 2: validate the edges
    CHECK(checkEdgesFile("data/edges.csv", list) == 0, "edges.csv has no invalid edges");

    // step 3: top 5 must match the hand-computed answer
    int expected[5];
    CHECK(readTop5(expected), "read TOP5_CANONICAL from expected.txt");

    PaperHeap* heap = buildHeapFromList(list);
    for (int i = 0; i < 5; i++) {
        PaperNode* node = extractMax(heap);
        CHECK(node != nullptr && node->data.citation_count == expected[i],
              "top-5 rank matches expected.txt");
    }
    heapFree(heap);

    list_destroy(list);
    TEST_SUMMARY();
}
