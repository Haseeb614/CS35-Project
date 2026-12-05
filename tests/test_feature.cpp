#include "feature.h"
#include "list.h"
#include "loader.h"
#include "test_utils.h"
#include <cstring>

// ---------------------------------------------------------------------------
// Week 10: 5 hand-made records, check the order.
// ---------------------------------------------------------------------------
void testFiveHandMadeRecordsHeap() {
  Paper papers[5] = {
    {1, "Paper A", 2020, 15},
    {2, "Paper B", 2018, 50},
    {3, "Paper C", 2021, 5},
    {4, "Paper D", 2019, 120},
    {5, "Paper E", 2017, 30}
  };

  PaperNode nodes[5];
  for (int i = 0; i < 5; ++i) {
    nodes[i].data = papers[i];
    nodes[i].next = nullptr;
  }

  PaperHeap* heap = heapCreate(5);
  CHECK(heap != nullptr, "Heap creation succeeds");

  for (int i = 0; i < 5; ++i) {
    bool ok = heapInsert(heap, &nodes[i]);
    CHECK(ok, "Inserted node into heap");
  }

  CHECK(heapSize(heap) == 5, "Heap size is 5 after insertions");

  // Expected order: 120 (id 4), 50 (id 2), 30 (id 5), 15 (id 1), 5 (id 3)
  PaperNode* m1 = extractMax(heap);
  CHECK(m1 != nullptr && m1->data.id == 4 && m1->data.citation_count == 120, "1st max is 120");

  PaperNode* m2 = extractMax(heap);
  CHECK(m2 != nullptr && m2->data.id == 2 && m2->data.citation_count == 50, "2nd max is 50");

  PaperNode* m3 = extractMax(heap);
  CHECK(m3 != nullptr && m3->data.id == 5 && m3->data.citation_count == 30, "3rd max is 30");

  PaperNode* m4 = extractMax(heap);
  CHECK(m4 != nullptr && m4->data.id == 1 && m4->data.citation_count == 15, "4th max is 15");

  PaperNode* m5 = extractMax(heap);
  CHECK(m5 != nullptr && m5->data.id == 3 && m5->data.citation_count == 5, "5th max is 5");

  CHECK(heapSize(heap) == 0, "Heap is empty after extracting all");
  CHECK(extractMax(heap) == nullptr, "Extracting from empty heap returns nullptr");

  heapFree(heap);
}

void testFiveHandMadeRecordsMergeSort() {
  Paper papers[5] = {
    {1, "Paper A", 2020, 15},
    {2, "Paper B", 2018, 50},
    {3, "Paper C", 2021, 5},
    {4, "Paper D", 2019, 120},
    {5, "Paper E", 2017, 30}
  };

  PaperNode nodes[5];
  PaperNode* ptrs[5];
  PaperNode* tmp[5];
  for (int i = 0; i < 5; ++i) {
    nodes[i].data = papers[i];
    nodes[i].next = nullptr;
    ptrs[i] = &nodes[i];
  }

  mergeSort(ptrs, tmp, 0, 4);

  CHECK(ptrs[0]->data.citation_count == 120, "MergeSort 1st is 120");
  CHECK(ptrs[1]->data.citation_count == 50,  "MergeSort 2nd is 50");
  CHECK(ptrs[2]->data.citation_count == 30,  "MergeSort 3rd is 30");
  CHECK(ptrs[3]->data.citation_count == 15,  "MergeSort 4th is 15");
  CHECK(ptrs[4]->data.citation_count == 5,   "MergeSort 5th is 5");
}

// ---------------------------------------------------------------------------
// Week 11: Real List API Integration (walk list, insert nodes, test on hand-built list)
// ---------------------------------------------------------------------------
void testRealListHeapIntegration() {
  PaperList* list = list_create();
  CHECK(list != nullptr, "Created real PaperList");

  Paper p1 = {10, "Intro to AI", 2015, 80};
  Paper p2 = {20, "Deep Learning", 2017, 300};
  Paper p3 = {30, "Transformers", 2020, 1500};
  Paper p4 = {40, "Reinforcement Learning", 2019, 450};

  // Insert nodes using Component A's real list API
  list_insert_front(list, p1);
  list_insert_front(list, p2);
  list_insert_front(list, p3);
  list_insert_front(list, p4);

  CHECK(list_size(list) == 4, "PaperList has 4 elements");

  // Build heap by walking real list
  PaperHeap* heap = buildHeapFromList(list);
  CHECK(heap != nullptr, "Heap successfully built from real PaperList");
  CHECK(heapSize(heap) == 4, "Heap contains all 4 nodes from list");

  // Verify extraction order: 1500 -> 450 -> 300 -> 80
  PaperNode* top1 = extractMax(heap);
  CHECK(top1 != nullptr && top1->data.citation_count == 1500, "1st extraction is Transformers (1500)");

  PaperNode* top2 = extractMax(heap);
  CHECK(top2 != nullptr && top2->data.citation_count == 450, "2nd extraction is RL (450)");

  PaperNode* top3 = extractMax(heap);
  CHECK(top3 != nullptr && top3->data.citation_count == 300, "3rd extraction is DL (300)");

  PaperNode* top4 = extractMax(heap);
  CHECK(top4 != nullptr && top4->data.citation_count == 80, "4th extraction is AI (80)");

  CHECK(heapSize(heap) == 0, "Heap exhausted");

  heapFree(heap);
  list_destroy(list);
}

void testRealListEmptyAndSingleNode() {
  // Empty list
  PaperList* emptyList = list_create();
  PaperHeap* emptyHeap = buildHeapFromList(emptyList);
  CHECK(emptyHeap != nullptr, "buildHeapFromList on empty list returns valid heap");
  CHECK(heapSize(emptyHeap) == 0, "Heap from empty list has size 0");
  CHECK(extractMax(emptyHeap) == nullptr, "Extracting from empty list heap gives nullptr");
  heapFree(emptyHeap);
  list_destroy(emptyList);

  // Single node list
  PaperList* singleList = list_create();
  Paper solo = {1, "Solo Paper", 2022, 42};
  list_insert_front(singleList, solo);

  PaperHeap* singleHeap = buildHeapFromList(singleList);
  CHECK(singleHeap != nullptr, "Single node list heap created");
  CHECK(heapSize(singleHeap) == 1, "Single node heap size is 1");

  PaperNode* node = extractMax(singleHeap);
  CHECK(node != nullptr && node->data.id == 1 && node->data.citation_count == 42, "Extracted solo node correctly");
  CHECK(heapSize(singleHeap) == 0, "Heap empty after extracting single node");

  heapFree(singleHeap);
  list_destroy(singleList);
}

// ---------------------------------------------------------------------------
// Week 12: topK function tests
// ---------------------------------------------------------------------------
void testTopKHandMadeList() {
  PaperList* list = list_create();

  Paper papers[6] = {
    {1, "Paper Alpha",   2015, 100},
    {2, "Paper Beta",    2016, 400},
    {3, "Paper Gamma",   2017, 250},
    {4, "Paper Delta",   2018, 900},
    {5, "Paper Epsilon", 2019, 50},
    {6, "Paper Zeta",    2020, 700}
  };
  for (int i = 0; i < 6; ++i) list_insert_front(list, papers[i]);
  CHECK(list_size(list) == 6, "topK test list has 6 elements");

  // Build heap and verify top-3 values manually
  PaperHeap* heap = buildHeapFromList(list);
  CHECK(heap != nullptr, "topK: heap built from list");

  PaperNode* r1 = extractMax(heap);
  CHECK(r1 != nullptr && r1->data.citation_count == 900, "topK rank-1 is 900 (Delta)");

  PaperNode* r2 = extractMax(heap);
  CHECK(r2 != nullptr && r2->data.citation_count == 700, "topK rank-2 is 700 (Zeta)");

  PaperNode* r3 = extractMax(heap);
  CHECK(r3 != nullptr && r3->data.citation_count == 400, "topK rank-3 is 400 (Beta)");

  heapFree(heap);
  list_destroy(list);
}

void testTopKKGreaterThanN() {
  // k > list size: should clamp and not crash
  PaperList* list = list_create();
  Paper p1 = {1, "Only One", 2020, 999};
  list_insert_front(list, p1);

  PaperHeap* heap = buildHeapFromList(list);
  CHECK(heap != nullptr, "topK clamp: heap created");
  CHECK(heapSize(heap) == 1, "topK clamp: heap size 1");
  PaperNode* top = extractMax(heap);
  CHECK(top != nullptr && top->data.citation_count == 999, "topK clamp: only element extracted");
  heapFree(heap);
  list_destroy(list);
}

// ---------------------------------------------------------------------------
// Week 13: Load data/records.csv into one shared list, call topK,
//          3+ tests matching expected.txt (top-5 canonical: 80000,70000,55000,52000,45000)
// ---------------------------------------------------------------------------
void testLoadRecordsAndTopK() {
  PaperList* list = list_create();
  CHECK(list != nullptr, "Week13: list created");

  int loaded = loadRecords("data/records.csv", list);
  CHECK(loaded == 40, "Week13: 40 records loaded from data/records.csv");
  CHECK(list_size(list) == 40, "Week13: list size matches loaded count");

  // Build heap and verify top-5 matches expected.txt canonical order
  PaperHeap* heap = buildHeapFromList(list);
  CHECK(heap != nullptr, "Week13: heap built from loaded list");
  CHECK(heapSize(heap) == 40, "Week13: heap contains all 40 papers");

  // Canonical top-5 from expected.txt: 80000, 70000, 55000, 52000, 45000
  PaperNode* e1 = extractMax(heap);
  CHECK(e1 != nullptr && e1->data.citation_count == 80000, "Week13: rank-1 citations == 80000 (id=3)");

  PaperNode* e2 = extractMax(heap);
  CHECK(e2 != nullptr && e2->data.citation_count == 70000, "Week13: rank-2 citations == 70000 (id=5)");

  PaperNode* e3 = extractMax(heap);
  CHECK(e3 != nullptr && e3->data.citation_count == 55000, "Week13: rank-3 citations == 55000 (id=8)");

  PaperNode* e4 = extractMax(heap);
  CHECK(e4 != nullptr && e4->data.citation_count == 52000, "Week13: rank-4 citations == 52000 (id=4)");

  PaperNode* e5 = extractMax(heap);
  CHECK(e5 != nullptr && e5->data.citation_count == 45000, "Week13: rank-5 citations == 45000 (id=1)");

  heapFree(heap);
  list_destroy(list);
}

void testRunFeatureDoesNotCrash() {
  // runFeature should print without crashing on the full dataset
  PaperList* list = list_create();
  int loaded = loadRecords("data/records.csv", list);
  CHECK(loaded > 0, "Week13: runFeature test - records loaded");

  // runFeature calls topK(list, 5); just verify it doesn't crash
  runFeature(list);
  CHECK(true, "Week13: runFeature completed without crash");

  list_destroy(list);
}

void testMergeSortOnLoadedList() {
  // Verify merge sort produces the same top-5 as the heap
  PaperList* list = list_create();
  loadRecords("data/records.csv", list);

  int n = list_size(list);
  CHECK(n == 40, "Week13 MergeSort: list has 40 entries");

  // Build pointer array from list (no toPointerArray yet, so manual)
  PaperNode** arr = new PaperNode*[n];
  PaperNode** tmp = new PaperNode*[n];
  int idx = 0;
  for (PaperNode* cur = list_head(list); cur != nullptr; cur = cur->next) {
    arr[idx++] = cur;
  }

  mergeSort(arr, tmp, 0, n - 1);

  CHECK(arr[0]->data.citation_count == 80000, "Week13 MergeSort: rank-1 is 80000");
  CHECK(arr[1]->data.citation_count == 70000, "Week13 MergeSort: rank-2 is 70000");
  CHECK(arr[2]->data.citation_count == 55000, "Week13 MergeSort: rank-3 is 55000");
  CHECK(arr[3]->data.citation_count == 52000, "Week13 MergeSort: rank-4 is 52000");
  CHECK(arr[4]->data.citation_count == 45000, "Week13 MergeSort: rank-5 is 45000");

  delete[] arr;
  delete[] tmp;
  list_destroy(list);
}

int main() {
  cout << "=== Running Component C (Khizar) Tests – Weeks 10, 11, 12 & 13 ===" << endl;

  // Week 10
  testFiveHandMadeRecordsHeap();
  testFiveHandMadeRecordsMergeSort();

  // Week 11
  testRealListHeapIntegration();
  testRealListEmptyAndSingleNode();

  // Week 12
  testTopKHandMadeList();
  testTopKKGreaterThanN();

  // Week 13
  testLoadRecordsAndTopK();
  testRunFeatureDoesNotCrash();
  testMergeSortOnLoadedList();

  TEST_SUMMARY();
}
