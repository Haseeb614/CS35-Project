// tests/test_graph.cpp
// Week 12: queue and stack tests. Graph and BFS/DFS tests are added later.
// Needs E's tests/test_utils.h (the CHECK(cond, msg) macro).

#include <iostream>
#include "test_utils.h"
#include "../src/queue.h"
#include "../src/stack.h"

void testQueueOrder() {
    Queue q;
    queueInit(q);
    enqueue(q, 1);
    enqueue(q, 2);
    enqueue(q, 3);
    CHECK(dequeue(q) == 1, "queue: first out is 1");
    CHECK(dequeue(q) == 2, "queue: second out is 2");
    CHECK(dequeue(q) == 3, "queue: third out is 3");
    queueFree(q);
}

void testStackOrder() {
    Stack s;
    stackInit(s);
    push(s, 1);
    push(s, 2);
    push(s, 3);
    CHECK(pop(s) == 3, "stack: first out is 3");
    CHECK(pop(s) == 2, "stack: second out is 2");
    CHECK(pop(s) == 1, "stack: third out is 1");
    stackFree(s);
}

void testQueueEmpty() {
    Queue q;
    queueInit(q);
    CHECK(isEmpty(q), "queue: new queue is empty");
    enqueue(q, 9);
    CHECK(!isEmpty(q), "queue: not empty after enqueue");
    dequeue(q);
    CHECK(isEmpty(q), "queue: empty again after dequeue");
    queueFree(q);
}

void testStackEmpty() {
    Stack s;
    stackInit(s);
    CHECK(isEmpty(s), "stack: new stack is empty");
    push(s, 9);
    CHECK(!isEmpty(s), "stack: not empty after push");
    pop(s);
    CHECK(isEmpty(s), "stack: empty again after pop");
    stackFree(s);
}

// Catches the bug where back is not reset to NULL when the queue empties.
void testQueueReuse() {
    Queue q;
    queueInit(q);
    enqueue(q, 5);
    CHECK(dequeue(q) == 5, "queue reuse: first value is 5");
    CHECK(isEmpty(q), "queue reuse: empty in between");
    enqueue(q, 7);
    CHECK(dequeue(q) == 7, "queue reuse: value after reuse is 7");
    queueFree(q);
}

// Leaves items inside so queueFree/stackFree must clean up (checked by make asan).
void testFreeWithItemsLeft() {
    Queue q;
    queueInit(q);
    enqueue(q, 1);
    enqueue(q, 2);
    queueFree(q);
    CHECK(isEmpty(q), "queue: empty after queueFree");

    Stack s;
    stackInit(s);
    push(s, 1);
    push(s, 2);
    stackFree(s);
    CHECK(isEmpty(s), "stack: empty after stackFree");
}

// Many items: order must hold for a bigger size, and asan checks the memory.
void testManyItems() {
    Queue q;
    queueInit(q);
    Stack s;
    stackInit(s);
    for (int i = 0; i < 1000; i++) {
        enqueue(q, i);
        push(s, i);
    }
    bool queueOk = true;
    bool stackOk = true;
    for (int i = 0; i < 1000; i++) {
        if (dequeue(q) != i) queueOk = false;
        if (pop(s) != 999 - i) stackOk = false;
    }
    CHECK(queueOk, "queue: 1000 items come out in order");
    CHECK(stackOk, "stack: 1000 items come out in reverse order");
    CHECK(isEmpty(q) && isEmpty(s), "queue and stack empty after 1000 items");
    queueFree(q);
    stackFree(s);
}

int main() {
    testQueueOrder();
    testStackOrder();
    testQueueEmpty();
    testStackEmpty();
    testQueueReuse();
    testFreeWithItemsLeft();
    testManyItems();
    return 0;
}
