#include <cstdio>
#include <cstring>
#include <fstream>
#include "test_utils.h"
#include "list.h"
#include "loader.h"
#include "validator.h"
#include "feature.h"
#include "hash.h"

Paper makePaper(int id, const char* title, int year, int citations) {
    Paper p;
    p.id = id;
    p.year = year;
    p.citation_count = citations;
    strncpy(p.title, title, sizeof(p.title) - 1);
    p.title[sizeof(p.title) - 1] = '\0';
    return p;
}

// Edge case 1: empty dataset
void testEmptyDataset() {
    PaperList* list = list_create();
    CHECK(list_size(list) == 0, "empty: new list has size 0");
    CHECK(list_head(list) == nullptr, "empty: head is null");
    CHECK(list_find(list, 1) == nullptr, "empty: find returns null");
    CHECK(!isDuplicate(list, 1), "empty: no duplicate");

    PaperHeap* heap = buildHeapFromList(list);
    CHECK(extractMax(heap) == nullptr, "empty: heap gives nothing");
    heapFree(heap);

    // file with only a header line
    std::ofstream out("tmp_empty.csv");
    out << "id,title,year,citations\n";
    out.close();
    CHECK(loadRecords("tmp_empty.csv", list) == 0, "empty: header-only file loads 0 records");
    CHECK(list_size(list) == 0, "empty: list still empty after load");
    remove("tmp_empty.csv");

    list_destroy(list);
}

// Edge case 2: single record
void testSingleRecord() {
    PaperList* list = list_create();
    CHECK(list_insert_front(list, makePaper(7, "Only Paper", 2020, 99)), "single: insert works");
    CHECK(list_size(list) == 1, "single: size is 1");
    CHECK(list_find(list, 7) != nullptr, "single: find the paper");
    CHECK(list_find(list, 8) == nullptr, "single: other id not found");

    PaperHeap* heap = buildHeapFromList(list);
    PaperNode* top = extractMax(heap);
    CHECK(top != nullptr && top->data.id == 7, "single: top paper is id 7");
    CHECK(extractMax(heap) == nullptr, "single: heap empty after one extract");
    heapFree(heap);

    CHECK(list_remove(list, 7), "single: remove works");
    CHECK(list_size(list) == 0, "single: size 0 after remove");
    list_destroy(list);
}

// Edge case 3: duplicate id must be rejected
void testDuplicateRejected() {
    PaperList* list = list_create();
    list_insert_front(list, makePaper(101, "First", 2015, 500));
    CHECK(isDuplicate(list, 101), "duplicate: id 101 detected");
    CHECK(!isDuplicate(list, 102), "duplicate: id 102 is new");

    list_clear(list);
    int loaded = loadRecords("data/bad_duplicate.csv", list);
    CHECK(loaded == 5, "duplicate: 5 of 7 rows loaded");
    CHECK(list_size(list) == 5, "duplicate: list has 5 papers");
    PaperNode* p = list_find(list, 101);
    CHECK(p != nullptr && p->data.year == 2015, "duplicate: first 101 kept, second rejected");
    PaperNode* q = list_find(list, 104);
    CHECK(q != nullptr && q->data.year == 2018, "duplicate: first 104 kept, second rejected");
    list_destroy(list);
}

// Edge case 4: lookup for a missing ID returns nullptr
void testMissingIdLookup() {
    PaperList* list = list_create();
    HashTable table;
    hashInit(&table, 10);

    CHECK(list_find(list, 9999) == nullptr, "missing: list_find on empty list returns nullptr");
    CHECK(hashFind(&table, 9999) == nullptr, "missing: hashFind on empty table returns nullptr");

    list_insert_front(list, makePaper(7, "Only Paper", 2020, 99));
    buildIndex(&table, list);

    CHECK(list_find(list, 9999) == nullptr, "missing: list_find missing id returns nullptr");
    CHECK(hashFind(&table, 9999) == nullptr, "missing: hashFind missing id returns nullptr");
    CHECK(hashFind(&table, 17) == nullptr, "missing: hashFind colliding bucket id returns nullptr");

    hashFree(&table);
    list_destroy(list);
}

// Edge case 5: forced hash-table collision (size 10, IDs 5, 15, 25)
void testForcedHashCollision() {
    PaperList* list = list_create();
    list_insert_front(list, makePaper(5, "Paper 5", 2018, 50));
    list_insert_front(list, makePaper(15, "Paper 15", 2019, 150));
    list_insert_front(list, makePaper(25, "Paper 25", 2020, 250));

    HashTable table;
    hashInit(&table, 10);
    CHECK(buildIndex(&table, list) == 3, "collision: buildIndex inserts all 3 colliding IDs");

    PaperNode* f5 = hashFind(&table, 5);
    PaperNode* f15 = hashFind(&table, 15);
    PaperNode* f25 = hashFind(&table, 25);

    CHECK(f5 != nullptr && f5 == list_find(list, 5), "collision: hashFind 5 matches list_find");
    CHECK(f15 != nullptr && f15 == list_find(list, 15), "collision: hashFind 15 matches list_find");
    CHECK(f25 != nullptr && f25 == list_find(list, 25), "collision: hashFind 25 matches list_find");
    CHECK(hashFind(&table, 35) == nullptr, "collision: missing ID 35 in same bucket returns nullptr");

    hashFree(&table);
    list_destroy(list);
}

int main() {
    testEmptyDataset();
    testSingleRecord();
    testDuplicateRejected();
    testMissingIdLookup();
    testForcedHashCollision();
    TEST_SUMMARY();
}
