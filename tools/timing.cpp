#include <chrono>
#include <iostream>

#include "../src/hash.h"
#include "../src/list.h"
#include "../src/loader.h"

// Week 13 starter for timing list_find (O(n)) vs hashFind (O(1) average).
// In Week 15, this will be extended to benchmark generated datasets of sizes
// 100, 500, 1000, 5000, and 10000.

int main() {
  PaperList* list = list_create();
  if (list == nullptr) {
    std::cout << "Failed to create PaperList." << std::endl;
    return 1;
  }

  int loaded = loadRecords("data/records.csv", list);
  if (loaded <= 0) {
    std::cout << "Failed to load data/records.csv" << std::endl;
    list_destroy(list);
    return 1;
  }

  // Choose bucket count roughly 2x the dataset size for low load factor.
  int capacity = loaded * 2 + 1;
  HashTable table;
  hashInit(&table, capacity);

  PaperNode* curr = list_head(list);
  while (curr != nullptr) {
    hashInsert(&table, curr->data.id, curr);
    curr = curr->next;
  }

  const int numLookups = 1000;
  int listHits = 0;
  int hashHits = 0;

  // Time 1000 linear list_find calls
  auto listStart = std::chrono::steady_clock::now();
  for (int i = 0; i < numLookups; i++) {
    int targetId = (i % loaded) + 1;
    if (list_find(list, targetId) != nullptr) {
      listHits++;
    }
  }
  auto listEnd = std::chrono::steady_clock::now();

  // Time 1000 hashFind calls
  auto hashStart = std::chrono::steady_clock::now();
  for (int i = 0; i < numLookups; i++) {
    int targetId = (i % loaded) + 1;
    if (hashFind(&table, targetId) != nullptr) {
      hashHits++;
    }
  }
  auto hashEnd = std::chrono::steady_clock::now();

  auto listUs = std::chrono::duration_cast<std::chrono::microseconds>(
                    listEnd - listStart)
                    .count();
  auto hashUs = std::chrono::duration_cast<std::chrono::microseconds>(
                    hashEnd - hashStart)
                    .count();

  std::cout << "Records loaded : " << loaded << std::endl;
  std::cout << "Lookups tested : " << numLookups << std::endl;
  std::cout << "list_find time : " << listUs << " us (hits=" << listHits << ")"
            << std::endl;
  std::cout << "hashFind time  : " << hashUs << " us (hits=" << hashHits << ")"
            << std::endl;

  hashFree(&table);
  list_destroy(list);
  return 0;
}
