#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "stack.h"

TEST_CASE("Stack: пустой стек")
{
    Stack stack;

    CHECK(stack.IsEmpty());
    CHECK(stack.Size() == 0);
}

TEST_CASE("Stack: Push и Size")
{
    Stack stack;

    stack.Push(1.5);
    CHECK_FALSE(stack.IsEmpty());
    CHECK(stack.Size() == 1);

    stack.Push(2.5);
    stack.Push(3.5);
    CHECK(stack.Size() == 3);
    CHECK_FALSE(stack.IsEmpty());

    stack.Clear();
}

TEST_CASE("Stack: Pop возвращает LIFO")
{
    Stack stack;

    stack.Push(10.0);
    stack.Push(20.0);
    stack.Push(30.0);

    CHECK(stack.Pop() == 30.0);
    CHECK(stack.Pop() == 20.0);
    CHECK(stack.Pop() == 10.0);
    CHECK(stack.IsEmpty());
    CHECK(stack.Size() == 0);
}

TEST_CASE("Stack: Pop на пустом возвращает -1.0")
{
    Stack stack;

    double v = stack.Pop();

    CHECK(v == -1.0);
    CHECK(stack.IsEmpty());
    CHECK(stack.Size() == 0);
}

TEST_CASE("Stack: повторный Pop на пустом не ломает стек")
{
    Stack stack;

    stack.Pop();
    stack.Pop();
    stack.Pop();

    CHECK(stack.Size() == 0);
    CHECK(stack.IsEmpty());
}

TEST_CASE("Stack: Front возвращает верхний без удаления")
{
    Stack stack;

    stack.Push(1.0);
    stack.Push(2.0);
    stack.Push(3.0);

    CHECK(stack.Front() == 3.0);
    CHECK(stack.Size() == 3);
    CHECK(stack.Front() == 3.0);
    CHECK(stack.Size() == 3);

    CHECK(stack.Pop() == 3.0);
    CHECK(stack.Front() == 2.0);
    CHECK(stack.Size() == 2);

    stack.Clear();
}

TEST_CASE("Stack: Front на пустом добавляет -1.0")
{
    Stack stack;

    double v = stack.Front();

    CHECK(v == -1.0);
    CHECK(stack.Size() == 1);
    CHECK_FALSE(stack.IsEmpty());

    CHECK(stack.Pop() == -1.0);
    CHECK(stack.IsEmpty());
}

TEST_CASE("Stack: Clear освобождает стек")
{
    Stack stack;

    stack.Push(1.0);
    stack.Push(2.0);
    stack.Push(3.0);

    stack.Clear();

    CHECK(stack.IsEmpty());
    CHECK(stack.Size() == 0);
}

TEST_CASE("Stack: Clear на пустом")
{
    Stack stack;

    stack.Clear();

    CHECK(stack.IsEmpty());
    CHECK(stack.Size() == 0);
}

TEST_CASE("Stack: после Clear можно снова Push")
{
    Stack stack;

    stack.Push(5.0);
    stack.Push(6.0);
    stack.Clear();

    stack.Push(7.0);

    CHECK(stack.Size() == 1);
    CHECK(stack.Pop() == 7.0);
    CHECK(stack.IsEmpty());
}

TEST_CASE("Stack: значение -1.0 допустимо")
{
    Stack stack;

    stack.Push(-1.0);

    CHECK_FALSE(stack.IsEmpty());
    CHECK(stack.Size() == 1);
    CHECK(stack.Pop() == -1.0);
    CHECK(stack.IsEmpty());
}

TEST_CASE("Stack: чередование Push и Pop")
{
    Stack stack;

    stack.Push(1.0);
    stack.Push(2.0);
    CHECK(stack.Pop() == 2.0);

    stack.Push(3.0);
    stack.Push(4.0);
    CHECK(stack.Size() == 3);

    CHECK(stack.Pop() == 4.0);
    CHECK(stack.Pop() == 3.0);
    CHECK(stack.Pop() == 1.0);
    CHECK(stack.IsEmpty());
}

TEST_CASE("Stack: много Push подряд")
{
    Stack stack;

    for(int i = 1; i <= 100; i++){
        stack.Push((double)i);
    }

    CHECK(stack.Size() == 100);
    CHECK(stack.Front() == 100.0);

    for(int i = 100; i >= 1; i--){
        CHECK(stack.Pop() == (double)i);
    }

    CHECK(stack.IsEmpty());
}
