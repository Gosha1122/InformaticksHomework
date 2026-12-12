#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "segmenttree.h"
#include "segmenttree.cpp"

#include <vector>

TEST_CASE("SegmentTree: build и calculate")
{
    SegmentTree<int> tree;
    std::vector<int> v = {1, 2, 3, 4, 5};

    tree.build(v);

    CHECK(tree.calculate(0) == 1);
    CHECK(tree.calculate(1) == 2);
    CHECK(tree.calculate(2) == 3);
    CHECK(tree.calculate(3) == 4);
    CHECK(tree.calculate(4) == 5);
}

TEST_CASE("SegmentTree: build пустого вектора")
{
    SegmentTree<int> tree;
    std::vector<int> v;

    CHECK_THROWS_AS(tree.build(v), std::exception);
}

TEST_CASE("SegmentTree: calculate на пустом дереве")
{
    SegmentTree<int> tree;

    CHECK_THROWS_AS(tree.calculate(0), std::exception);
}

TEST_CASE("SegmentTree: update на пустом дереве")
{
    SegmentTree<int> tree;

    CHECK_THROWS_AS(tree.update(0, 0, 5), std::exception);
}

TEST_CASE("SegmentTree: update с l > r")
{
    SegmentTree<int> tree;
    std::vector<int> v = {1, 2, 3};
    tree.build(v);

    CHECK_THROWS_AS(tree.update(2, 1, 5), std::exception);
    CHECK_THROWS_AS(tree.update(5, 0, 5), std::exception);
}

TEST_CASE("SegmentTree: update за границы")
{
    SegmentTree<int> tree;
    std::vector<int> v = {1, 2, 3};
    tree.build(v);

    CHECK_THROWS_AS(tree.update(-1, 1, 5), std::exception);
    CHECK_THROWS_AS(tree.update(0, 3, 5), std::exception);
    CHECK_THROWS_AS(tree.update(0, 100, 5), std::exception);
    CHECK_THROWS_AS(tree.update(-5, -1, 5), std::exception);
}

TEST_CASE("SegmentTree: calculate за границы")
{
    SegmentTree<int> tree;
    std::vector<int> v = {1, 2, 3};
    tree.build(v);

    CHECK_THROWS_AS(tree.calculate(-1), std::exception);
    CHECK_THROWS_AS(tree.calculate(3), std::exception);
    CHECK_THROWS_AS(tree.calculate(100), std::exception);
}

TEST_CASE("SegmentTree: update одного элемента")
{
    SegmentTree<int> tree;
    std::vector<int> v = {10, 20, 30, 40, 50};
    tree.build(v);

    tree.update(1, 1, 100);

    CHECK(tree.calculate(0) == 10);
    CHECK(tree.calculate(1) == 120);
    CHECK(tree.calculate(2) == 30);
    CHECK(tree.calculate(3) == 40);
    CHECK(tree.calculate(4) == 50);
}

TEST_CASE("SegmentTree: update диапазона")
{
    SegmentTree<int> tree;
    std::vector<int> v = {1, 2, 3, 4, 5};
    tree.build(v);

    tree.update(1, 3, 10);

    CHECK(tree.calculate(0) == 1);
    CHECK(tree.calculate(1) == 12);
    CHECK(tree.calculate(2) == 13);
    CHECK(tree.calculate(3) == 14);
    CHECK(tree.calculate(4) == 5);
}

TEST_CASE("SegmentTree: update всего диапазона")
{
    SegmentTree<int> tree;
    std::vector<int> v = {1, 2, 3};
    tree.build(v);

    tree.update(0, 2, 100);

    CHECK(tree.calculate(0) == 101);
    CHECK(tree.calculate(1) == 102);
    CHECK(tree.calculate(2) == 103);
}

TEST_CASE("SegmentTree: несколько update накапливаются")
{
    SegmentTree<int> tree;
    std::vector<int> v = {0, 0, 0, 0};
    tree.build(v);

    tree.update(0, 3, 1);
    tree.update(1, 2, 10);
    tree.update(2, 2, 100);

    CHECK(tree.calculate(0) == 1);
    CHECK(tree.calculate(1) == 11);
    CHECK(tree.calculate(2) == 111);
    CHECK(tree.calculate(3) == 1);
}

TEST_CASE("SegmentTree: update с отрицательным value")
{
    SegmentTree<int> tree;
    std::vector<int> v = {10, 20, 30};
    tree.build(v);

    tree.update(0, 2, -5);

    CHECK(tree.calculate(0) == 5);
    CHECK(tree.calculate(1) == 15);
    CHECK(tree.calculate(2) == 25);
}

TEST_CASE("SegmentTree: update нулём ничего не меняет")
{
    SegmentTree<int> tree;
    std::vector<int> v = {1, 2, 3};
    tree.build(v);

    tree.update(0, 2, 0);

    CHECK(tree.calculate(0) == 1);
    CHECK(tree.calculate(1) == 2);
    CHECK(tree.calculate(2) == 3);
}

TEST_CASE("SegmentTree: один элемент")
{
    SegmentTree<int> tree;
    std::vector<int> v = {42};
    tree.build(v);

    CHECK(tree.calculate(0) == 42);

    tree.update(0, 0, 8);
    CHECK(tree.calculate(0) == 50);
}

TEST_CASE("SegmentTree: два элемента")
{
    SegmentTree<int> tree;
    std::vector<int> v = {1, 2};
    tree.build(v);

    tree.update(0, 1, 10);
    CHECK(tree.calculate(0) == 11);
    CHECK(tree.calculate(1) == 12);

    tree.update(0, 0, 5);
    CHECK(tree.calculate(0) == 16);
    CHECK(tree.calculate(1) == 12);
}

TEST_CASE("SegmentTree: повторный build заменяет дерево")
{
    SegmentTree<int> tree;
    std::vector<int> v1 = {1, 2, 3};
    std::vector<int> v2 = {100, 200};

    tree.build(v1);
    tree.update(0, 2, 5);

    tree.build(v2);

    CHECK(tree.calculate(0) == 100);
    CHECK(tree.calculate(1) == 200);
}

TEST_CASE("SegmentTree: update и calculate на double")
{
    SegmentTree<double> tree;
    std::vector<double> v = {1.5, 2.5, 3.5};
    tree.build(v);

    tree.update(0, 2, 0.5);

    CHECK(tree.calculate(0) == 2.0);
    CHECK(tree.calculate(1) == 3.0);
    CHECK(tree.calculate(2) == 4.0);
}
