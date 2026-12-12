#ifndef QUEUE_H
#define QUEUE_H

#include <cstddef>

// Linked queue of ints (first in, first out). No STL.
// BFS will store graph indices in it.

struct QNode {
    int value;
    QNode* next;
};

struct Queue {
    QNode* front;  // next item to leave
    QNode* back;   // last item that joined
};

// Start empty.
inline void queueInit(Queue& q) {
    q.front = NULL;
    q.back = NULL;
}

// Add a value at the back. O(1).
inline void enqueue(Queue& q, int value) {
    QNode* n = new QNode;
    n->value = value;
    n->next = NULL;
    if (q.back == NULL) {      // queue was empty: new node is both front and back
        q.front = n;
        q.back = n;
    } else {                   // otherwise hang it after the current back
        q.back->next = n;
        q.back = n;
    }
}

// Remove and return the front value. O(1). Caller must check isEmpty first.
inline int dequeue(Queue& q) {
    QNode* old = q.front;
    int v = old->value;
    q.front = old->next;
    if (q.front == NULL) {     // queue is now empty: back must not dangle
        q.back = NULL;
    }
    delete old;
    return v;
}

inline bool isEmpty(const Queue& q) {
    return q.front == NULL;
}

// Delete every node still left.
inline void queueFree(Queue& q) {
    while (!isEmpty(q)) {
        dequeue(q);
    }
}

#endif
