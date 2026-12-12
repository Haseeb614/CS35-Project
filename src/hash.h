#ifndef HASH_H
#define HASH_H

#include "list.h"

// Hand-built Hash Table with separate chaining for O(1) average paper lookup.
// Zero STL containers used.

struct HashNode {
  int id;
  PaperNode* paperNode;
  HashNode* next;
};

struct HashTable {
  HashNode** buckets;
  int capacity;  // number of buckets
  int size;      // number of stored entries
};

// Initializes the hash table with the given number of buckets (capacity).
// Allocates the buckets array and sets each bucket pointer to nullptr.
void hashInit(HashTable* table, int capacity);

// Inserts a paper ID and its PaperNode pointer into the hash table.
// Uses separate chaining (id % capacity) to handle collisions.
bool hashInsert(HashTable* table, int id, PaperNode* paperNode);

// Searches for a paper ID in the hash table.
// Returns the PaperNode pointer if found, or nullptr if not found.
PaperNode* hashFind(const HashTable* table, int id);

// Loops over all nodes in list and inserts their PaperNode* pointers into table.
// Assumes table has already been initialized with hashInit.
// Returns the number of entries inserted.
int buildIndex(HashTable* table, PaperList* list);

// Frees all HashNodes and the buckets array, resetting the table. Safe on nullptr.
void hashFree(HashTable* table);

#endif  // HASH_H
