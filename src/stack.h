#ifndef STACK_H
#define STACK_H

#include <cstddef>

// Linked stack of ints (last in, first out). No STL.
// DFS can use it instead of recursion.

struct SNode {
    int value;
    SNode* next;
};

struct Stack {
    SNode* top;  // the most recently pushed item
};

// Start empty.
inline void stackInit(Stack& s) {
    s.top = NULL;
}

// Put a value on top. O(1).
inline void push(Stack& s, int value) {
    SNode* n = new SNode;
    n->value = value;
    n->next = s.top;           // new node points at the old top
    s.top = n;                 // and becomes the new top
}

// Remove and return the top value. O(1). Caller must check isEmpty first.
inline int pop(Stack& s) {
    SNode* old = s.top;
    int v = old->value;
    s.top = old->next;
    delete old;
    return v;
}

inline bool isEmpty(const Stack& s) {
    return s.top == NULL;
}

// Delete every node still left.
inline void stackFree(Stack& s) {
    while (!isEmpty(s)) {
        pop(s);
    }
}

#endif
