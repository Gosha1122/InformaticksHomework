#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "maxheap.h"

TEST_CASE("MaxHeap: пустая куча")
{
    MaxHeap heap;

    CHECK(heap.count() == 0);
    CHECK(heap.top() == nullptr);
    CHECK(heap.pop() == -1);
    CHECK(heap.count() == 0);
}

TEST_CASE("MaxHeap: push одного элемента")
{
    MaxHeap heap;

    heap.push(42);

    CHECK(heap.count() == 1);
    CHECK(heap.top() != nullptr);
    CHECK(heap.top()->value == 42);
}

TEST_CASE("MaxHeap: pop одного элемента")
{
    MaxHeap heap;

    heap.push(42);

    CHECK(heap.pop() == 42);
    CHECK(heap.count() == 0);
    CHECK(heap.top() == nullptr);
}

TEST_CASE("MaxHeap: top возвращает максимум")
{
    MaxHeap heap;

    heap.push(5);
    heap.push(10);
    heap.push(3);
    heap.push(7);

    CHECK(heap.top()->value == 10);
    CHECK(heap.count() == 4);
}

TEST_CASE("MaxHeap: pop в порядке убывания")
{
    MaxHeap heap;

    heap.push(5);
    heap.push(10);
    heap.push(3);
    heap.push(7);
    heap.push(1);

    CHECK(heap.pop() == 10);
    CHECK(heap.pop() == 7);
    CHECK(heap.pop() == 5);
    CHECK(heap.pop() == 3);
    CHECK(heap.pop() == 1);
    CHECK(heap.count() == 0);
}

TEST_CASE("MaxHeap: push по возрастанию")
{
    MaxHeap heap;

    for(int i = 1; i <= 10; i++){
        heap.push(i);
    }

    CHECK(heap.count() == 10);
    CHECK(heap.top()->value == 10);

    for(int i = 10; i >= 1; i--){
        CHECK(heap.pop() == i);
    }
    CHECK(heap.count() == 0);
}

TEST_CASE("MaxHeap: push по убыванию")
{
    MaxHeap heap;

    for(int i = 10; i >= 1; i--){
        heap.push(i);
    }

    CHECK(heap.count() == 10);
    CHECK(heap.top()->value == 10);

    for(int i = 10; i >= 1; i--){
        CHECK(heap.pop() == i);
    }
}

TEST_CASE("MaxHeap: дубликаты")
{
    MaxHeap heap;

    heap.push(5);
    heap.push(5);
    heap.push(5);

    CHECK(heap.count() == 3);
    CHECK(heap.top()->value == 5);

    CHECK(heap.pop() == 5);
    CHECK(heap.pop() == 5);
    CHECK(heap.pop() == 5);
    CHECK(heap.count() == 0);
}

TEST_CASE("MaxHeap: отрицательные значения")
{
    MaxHeap heap;

    heap.push(-5);
    heap.push(-1);
    heap.push(-10);
    heap.push(-3);

    CHECK(heap.top()->value == -1);
    CHECK(heap.pop() == -1);
    CHECK(heap.pop() == -3);
    CHECK(heap.pop() == -5);
    CHECK(heap.pop() == -10);
}

TEST_CASE("MaxHeap: смешанные положительные и отрицательные")
{
    MaxHeap heap;

    heap.push(-5);
    heap.push(10);
    heap.push(0);
    heap.push(-100);
    heap.push(50);

    CHECK(heap.pop() == 50);
    CHECK(heap.pop() == 10);
    CHECK(heap.pop() == 0);
    CHECK(heap.pop() == -5);
    CHECK(heap.pop() == -100);
}

TEST_CASE("MaxHeap: чередование push и pop")
{
    MaxHeap heap;

    heap.push(3);
    heap.push(1);
    heap.push(4);

    CHECK(heap.pop() == 4);
    CHECK(heap.count() == 2);

    heap.push(2);
    heap.push(5);

    CHECK(heap.pop() == 5);
    CHECK(heap.pop() == 3);
    CHECK(heap.pop() == 2);
    CHECK(heap.pop() == 1);
    CHECK(heap.count() == 0);
}

TEST_CASE("MaxHeap: heap property после чередования")
{
    MaxHeap heap;

    for(int i = 1; i <= 20; i++){
        heap.push(i);
    }

    CHECK(heap.pop() == 20);
    CHECK(heap.top()->value == 19);
    CHECK(heap.pop() == 19);
    CHECK(heap.top()->value == 18);
    CHECK(heap.count() == 18);
}

TEST_CASE("MaxHeap: pop на пустой не портит кучу")
{
    MaxHeap heap;

    CHECK(heap.pop() == -1);
    CHECK(heap.pop() == -1);
    CHECK(heap.pop() == -1);

    CHECK(heap.count() == 0);
    CHECK(heap.top() == nullptr);
}

TEST_CASE("MaxHeap: после опустошения можно снова пушить")
{
    MaxHeap heap;

    heap.push(1);
    heap.push(2);
    CHECK(heap.pop() == 2);
    CHECK(heap.pop() == 1);
    CHECK(heap.count() == 0);

    heap.push(100);
    heap.push(50);
    CHECK(heap.count() == 2);
    CHECK(heap.top()->value == 100);
    CHECK(heap.pop() == 100);
    CHECK(heap.pop() == 50);
}

TEST_CASE("MaxHeap: много push подряд")
{
    MaxHeap heap;

    for(int i = 1; i <= 100; i++){
        heap.push(i);
    }

    CHECK(heap.count() == 100);
    CHECK(heap.top()->value == 100);

    for(int i = 100; i >= 1; i--){
        CHECK(heap.pop() == i);
    }

    CHECK(heap.count() == 0);
    CHECK(heap.top() == nullptr);
}

TEST_CASE("MaxHeap: значения на границе int")
{
    MaxHeap heap;

    heap.push(2147483647);
    heap.push(-2147483647 - 1);

    CHECK(heap.top()->value == 2147483647);
    CHECK(heap.pop() == 2147483647);
    CHECK(heap.pop() == -2147483647 - 1);
    CHECK(heap.count() == 0);
}