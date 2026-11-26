#include <benchmark/benchmark.h>
#include "SinglyLinkedList.hpp"
#include "DoublyLinkedList.hpp"
#include "DynamicArray.hpp"
#include "HashTable.hpp"
#include "Queue.hpp"
#include "Stack.hpp"
#include "AVLTree.hpp"
#include <string>

static void BM_SinglyList_PushBack(benchmark::State& state) {
    SinglyLinkedList l;
    for (auto _ : state) {
        (void)_;
        l.push_back("test");
    }
}
BENCHMARK(BM_SinglyList_PushBack);

static void BM_DoublyList_PushBack(benchmark::State& state) {
    DoublyLinkedList l;
    for (auto _ : state) {
        (void)_;
        l.push_back("test");
    }
}
BENCHMARK(BM_DoublyList_PushBack);

static void BM_DynamicArray_PushBack(benchmark::State& state) {
    DynamicArray a;
    for (auto _ : state) {
        (void)_;
        a.push_back("test");
    }
}
BENCHMARK(BM_DynamicArray_PushBack);

static void BM_HashTable_Insert(benchmark::State& state) {
    HashTable<int> h(100);
    int i = 0;
    for (auto _ : state) {
        (void)_;
        h.insert("key" + std::to_string(i++), i);
    }
}
BENCHMARK(BM_HashTable_Insert);

static void BM_Queue_Push(benchmark::State& state) {
    Queue q;
    for (auto _ : state) {
        (void)_;
        q.push("test");
    }
}
BENCHMARK(BM_Queue_Push);

static void BM_Stack_Push(benchmark::State& state) {
    Stack s;
    for (auto _ : state) {
        (void)_;
        s.push("test");
    }
}
BENCHMARK(BM_Stack_Push);

static void BM_AVLTree_Insert(benchmark::State& state) {
    AVLTree t;
    int i = 0;
    for (auto _ : state) {
        (void)_;
        t.insert(i++);
    }
}
BENCHMARK(BM_AVLTree_Insert);

BENCHMARK_MAIN();