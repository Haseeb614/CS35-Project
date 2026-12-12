#include "hash.h"

// Helper to compute a non-negative bucket index for a given paper ID.
static int hashIndex(int id, int capacity) {
  int idx = id % capacity;
  if (idx < 0) {
    idx += capacity;
  }
  return idx;
}

void hashInit(HashTable* table, int capacity) {
  if (table == nullptr) {
    return;
  }
  if (capacity <= 0) {
    table->buckets = nullptr;
    table->capacity = 0;
    table->size = 0;
    return;
  }

  table->buckets = new HashNode*[capacity];
  for (int i = 0; i < capacity; i++) {
    table->buckets[i] = nullptr;
  }
  table->capacity = capacity;
  table->size = 0;
}

bool hashInsert(HashTable* table, int id, PaperNode* paperNode) {
  if (table == nullptr || table->buckets == nullptr || table->capacity <= 0 ||
      paperNode == nullptr) {
    return false;
  }

  int idx = hashIndex(id, table->capacity);

  // Reject duplicate IDs so each paper ID appears at most once in the table.
  HashNode* curr = table->buckets[idx];
  while (curr != nullptr) {
    if (curr->id == id) {
      return false;
    }
    curr = curr->next;
  }

  // Prepend new node to the bucket's chain (O(1) insert).
  HashNode* newNode = new HashNode;
  newNode->id = id;
  newNode->paperNode = paperNode;
  newNode->next = table->buckets[idx];
  table->buckets[idx] = newNode;
  table->size++;

  return true;
}

PaperNode* hashFind(const HashTable* table, int id) {
  if (table == nullptr || table->buckets == nullptr || table->capacity <= 0) {
    return nullptr;
  }

  int idx = hashIndex(id, table->capacity);
  HashNode* curr = table->buckets[idx];
  while (curr != nullptr) {
    if (curr->id == id) {
      return curr->paperNode;
    }
    curr = curr->next;
  }

  return nullptr;
}

int buildIndex(HashTable* table, PaperList* list) {
  if (table == nullptr || table->buckets == nullptr || table->capacity <= 0 ||
      list == nullptr) {
    return 0;
  }

  int inserted = 0;
  PaperNode* curr = list_head(list);
  while (curr != nullptr) {
    if (hashInsert(table, curr->data.id, curr)) {
      inserted++;
    }
    curr = curr->next;
  }
  return inserted;
}

void hashFree(HashTable* table) {
  if (table == nullptr) {
    return;
  }

  if (table->buckets != nullptr) {
    for (int i = 0; i < table->capacity; i++) {
      HashNode* curr = table->buckets[i];
      while (curr != nullptr) {
        HashNode* nextNode = curr->next;
        delete curr;
        curr = nextNode;
      }
      table->buckets[i] = nullptr;
    }
    delete[] table->buckets;
    table->buckets = nullptr;
  }

  table->capacity = 0;
  table->size = 0;
}
