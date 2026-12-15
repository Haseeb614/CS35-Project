#include <cstring>

#include "hash.h"
#include "list.h"
#include "record.h"
#include "test_utils.h"

namespace {

Paper makePaper(int id, const char* title, int year, int citations) {
  Paper p{};
  p.id = id;
  p.year = year;
  p.citation_count = citations;
  std::strncpy(p.title, title, sizeof(p.title) - 1);
  p.title[sizeof(p.title) - 1] = '\0';
  return p;
}

void test_insert_and_find() {
  PaperList* list = list_create();
  list_insert_front(list, makePaper(101, "Paper A", 2020, 10));
  list_insert_front(list, makePaper(202, "Paper B", 2021, 20));

  PaperNode* node101 = list_find(list, 101);
  PaperNode* node202 = list_find(list, 202);

  HashTable table;
  hashInit(&table, 10);

  CHECK(hashInsert(&table, 101, node101), "insert paper 101");
  CHECK(hashInsert(&table, 202, node202), "insert paper 202");
  CHECK(!hashInsert(&table, 101, node101), "reject duplicate id 101");
  CHECK(table.size == 2, "hash table size is 2 after duplicate rejection");

  CHECK(hashFind(&table, 101) == node101, "hashFind 101 returns exact PaperNode*");
  CHECK(hashFind(&table, 202) == node202, "hashFind 202 returns exact PaperNode*");

  hashFree(&table);
  list_destroy(list);
}

void test_forced_collision() {
  // Week 14 requirement: table size 10, insert IDs 5, 15, 25, check all three are found.
  PaperList* list = list_create();
  list_insert_front(list, makePaper(5, "Paper 5", 2018, 5));
  list_insert_front(list, makePaper(15, "Paper 15", 2019, 15));
  list_insert_front(list, makePaper(25, "Paper 25", 2020, 25));

  PaperNode* n5 = list_find(list, 5);
  PaperNode* n15 = list_find(list, 15);
  PaperNode* n25 = list_find(list, 25);

  HashTable table;
  hashInit(&table, 10);

  CHECK(hashInsert(&table, 5, n5), "forced collision insert 5");
  CHECK(hashInsert(&table, 15, n15), "forced collision insert 15");
  CHECK(hashInsert(&table, 25, n25), "forced collision insert 25");
  CHECK(table.size == 3, "all 3 colliding entries stored");

  PaperNode* f5 = hashFind(&table, 5);
  PaperNode* f15 = hashFind(&table, 15);
  PaperNode* f25 = hashFind(&table, 25);

  CHECK(f5 == n5 && f5 != nullptr && f5->data.id == 5, "forced collision found id 5");
  CHECK(f15 == n15 && f15 != nullptr && f15->data.id == 15, "forced collision found id 15");
  CHECK(f25 == n25 && f25 != nullptr && f25->data.id == 25, "forced collision found id 25");

  hashFree(&table);
  list_destroy(list);
}

void test_missing_id_returns_null() {
  HashTable table;
  hashInit(&table, 10);

  CHECK(hashFind(&table, 42) == nullptr, "hashFind on empty table returns nullptr");

  PaperList* list = list_create();
  list_insert_front(list, makePaper(7, "Paper 7", 2022, 12));
  hashInsert(&table, 7, list_find(list, 7));

  CHECK(hashFind(&table, 999) == nullptr, "hashFind missing positive id returns nullptr");
  CHECK(hashFind(&table, 17) == nullptr, "hashFind missing colliding id returns nullptr");
  CHECK(hashFind(&table, -5) == nullptr, "hashFind negative id returns nullptr");

  hashFree(&table);
  list_destroy(list);
}

void test_build_index_and_free() {
  PaperList* list = list_create();
  list_insert_front(list, makePaper(1, "Alpha", 2015, 100));
  list_insert_front(list, makePaper(11, "Beta", 2016, 200));
  list_insert_front(list, makePaper(21, "Gamma", 2017, 300));
  list_insert_front(list, makePaper(32, "Delta", 2018, 400));

  HashTable table;
  hashInit(&table, 10);

  int indexed = buildIndex(&table, list);
  CHECK(indexed == 4, "buildIndex returns 4 inserted entries");
  CHECK(table.size == list_size(list), "table.size matches list_size");

  CHECK(hashFind(&table, 1) == list_find(list, 1), "buildIndex shares pointer for id 1");
  CHECK(hashFind(&table, 11) == list_find(list, 11), "buildIndex shares pointer for id 11");
  CHECK(hashFind(&table, 21) == list_find(list, 21), "buildIndex shares pointer for id 21");
  CHECK(hashFind(&table, 32) == list_find(list, 32), "buildIndex shares pointer for id 32");

  hashFree(&table);
  CHECK(table.buckets == nullptr && table.capacity == 0 && table.size == 0,
        "hashFree resets table fields");
  hashFree(nullptr);

  list_destroy(list);
}

}  // namespace

int main() {
  test_insert_and_find();
  test_forced_collision();
  test_missing_id_returns_null();
  test_build_index_and_free();
  TEST_SUMMARY();
}
