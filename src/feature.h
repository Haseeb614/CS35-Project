#ifndef FEATURE_H
#define FEATURE_H

#include "list.h"

// Max-Heap data structure storing PaperNode pointers (no STL containers)
struct PaperHeap {
  PaperNode** data;
  int size;
  int capacity;
};

// Heap lifecycle
PaperHeap* heapCreate(int capacity = 16);
void heapFree(PaperHeap* heap);

// Core heap operations
bool heapInsert(PaperHeap* heap, PaperNode* node);
PaperNode* extractMax(PaperHeap* heap);
int heapSize(const PaperHeap* heap);

// Week 11: Real List API Integration
// Walks the PaperList and inserts every PaperNode into a freshly created heap
PaperHeap* buildHeapFromList(PaperList* list);

// Sort track (merge sort on pointer array)
void mergeSort(PaperNode** arr, PaperNode** tmp, int left, int right);

// Week 12: topK
// Extracts and prints the top-k papers by citation count using the heap.
// Builds a temporary heap from the list, extracts k times, prints results.
// If k > list size, prints all.
void topK(PaperList* list, int k);

// Week 13: runFeature
// Entry point called by main.cpp: loads the shared list, calls topK(5).
// Prints a header and delegates to topK.
void runFeature(PaperList* list);

#endif // FEATURE_H
