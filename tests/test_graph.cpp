// tests/test_graph.cpp
// Week 12: queue and stack tests. Graph and BFS/DFS tests are added later.
// Needs E's tests/test_utils.h (the CHECK(cond, msg) macro).

#include <cstring>
#include <iostream>
#include "test_utils.h"
#include "../src/graph.h"
#include "../src/hash.h"
#include "../src/list.h"
#include "../src/loader.h"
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

Paper makeGraphTestPaper(int id) {
    Paper p{};
    p.id = id;
    p.year = 2020;
    p.citation_count = 10;
    std::strncpy(p.title, "Test Paper", sizeof(p.title) - 1);
    p.title[sizeof(p.title) - 1] = '\0';
    return p;
}

bool containsId(const int* arr, int count, int target) {
    for (int i = 0; i < count; i++) {
        if (arr[i] == target) return true;
    }
    return false;
}

void testBuildGraphAndEdgeValidation() {
    PaperList* list = list_create();
    int loaded = loadRecords("data/records.csv", list);
    CHECK(loaded == 40, "graph: loaded 40 records");

    HashTable table;
    hashInit(&table, 83);
    buildIndex(&table, list);

    Graph g = buildGraph(list, "data/edges.csv", &table);
    CHECK(g.n == 40, "graph: 40 vertices");
    CHECK(countEdges(g) == 47, "graph: 47 directed edges");
    freeGraph(g);
    hashFree(&table);
    list_destroy(list);

    // Invalid edges in data/bad_edge.csv must be skipped (only 2 of 7 valid).
    PaperList* badList = list_create();
    for (int id = 101; id <= 105; id++) {
        list_insert_front(badList, makeGraphTestPaper(id));
    }
    Graph badG = buildGraph(badList, "data/bad_edge.csv");
    CHECK(badG.n == 5, "graph bad_edge: 5 vertices");
    CHECK(countEdges(badG) == 2, "graph bad_edge: skips 5 invalid edges, keeps 2 valid");
    freeGraph(badG);
    list_destroy(badList);
}

void testBfsReachableFrom26() {
    PaperList* list = list_create();
    loadRecords("data/records.csv", list);
    HashTable table;
    hashInit(&table, 83);
    buildIndex(&table, list);
    Graph g = buildGraph(list, "data/edges.csv", &table);

    int order[64];
    int visitedCount = bfs(g, 26, order, 64, false);
    CHECK(visitedCount == 10, "bfs from 26: visits 10 papers (start + 9 reachable)");
    CHECK(order[0] == 26, "bfs from 26: first visited is start paper 26");

    const int expected[9] = {1, 2, 3, 5, 8, 9, 10, 15, 18};
    bool allFound = true;
    for (int i = 0; i < 9; i++) {
        if (!containsId(order + 1, visitedCount - 1, expected[i])) {
            allFound = false;
        }
    }
    CHECK(allFound, "bfs from 26: reachable set matches {1,2,3,5,8,9,10,15,18}");
    CHECK(bfs(g, 9999, order, 64, false) == 0, "bfs missing id returns 0");

    freeGraph(g);
    hashFree(&table);
    list_destroy(list);
}

void testDfsReachableFrom26() {
    PaperList* list = list_create();
    loadRecords("data/records.csv", list);
    Graph g = buildGraph(list, "data/edges.csv");

    int order[64];
    int visitedCount = dfs(g, 26, order, 64, false);
    CHECK(visitedCount == 10, "dfs from 26: visits 10 papers (start + 9 reachable)");

    const int expectedPreorder[10] = {26, 5, 3, 10, 8, 9, 18, 15, 2, 1};
    bool orderOk = (visitedCount == 10);
    for (int i = 0; i < 10 && orderOk; i++) {
        if (order[i] != expectedPreorder[i]) orderOk = false;
    }
    CHECK(orderOk, "dfs from 26: preorder matches file-order traversal");

    freeGraph(g);
    list_destroy(list);
}

void testCyclicGraphNoInfiniteLoop() {
    PaperList* list = list_create();
    int loaded = loadRecords("data/cyclic_records.csv", list);
    CHECK(loaded == 6, "cyclic: loaded 6 records");

    Graph cg = buildGraph(list, "data/cyclic.csv");
    CHECK(cg.n == 6 && countEdges(cg) == 7, "cyclic: 6 vertices, 7 edges");

    int bOrder[16];
    int bCount = bfs(cg, 1, bOrder, 16, false);
    const int expectedBfs[6] = {1, 2, 3, 4, 5, 6};
    bool bfsOk = (bCount == 6);
    for (int i = 0; i < 6 && bfsOk; i++) {
        if (bOrder[i] != expectedBfs[i]) bfsOk = false;
    }
    CHECK(bfsOk, "cyclic bfs from 1: visits {1,2,3,4,5,6} without hanging");

    int dOrder[16];
    int dCount = dfs(cg, 1, dOrder, 16, false);
    const int expectedDfs[6] = {1, 2, 4, 5, 6, 3};
    bool dfsOk = (dCount == 6);
    for (int i = 0; i < 6 && dfsOk; i++) {
        if (dOrder[i] != expectedDfs[i]) dfsOk = false;
    }
    CHECK(dfsOk, "cyclic dfs from 1: visits {1,2,4,5,6,3} without hanging");

    freeGraph(cg);
    list_destroy(list);
}

int main() {
    testQueueOrder();
    testStackOrder();
    testQueueEmpty();
    testStackEmpty();
    testQueueReuse();
    testFreeWithItemsLeft();
    testManyItems();
    testBuildGraphAndEdgeValidation();
    testBfsReachableFrom26();
    testDfsReachableFrom26();
    testCyclicGraphNoInfiniteLoop();
    TEST_SUMMARY();
}
