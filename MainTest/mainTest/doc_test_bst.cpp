#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "binarytree.h"

TEST_CASE("BST: пустое дерево")
{
    BinaryTree tree;

    CHECK(tree.isEmpty());
    CHECK(tree.size() == 0);
    CHECK(tree.unique_size() == 0);
    CHECK_FALSE(tree.contains(1));
    CHECK_FALSE(tree.contains(0));
    CHECK_FALSE(tree.contains(-100));
}

TEST_CASE("BST: вставка одного элемента")
{
    BinaryTree tree;

    tree.insert(5);

    CHECK_FALSE(tree.isEmpty());
    CHECK(tree.contains(5));
    CHECK(tree.size() == 1);
    CHECK(tree.unique_size() == 1);
}

TEST_CASE("BST: contains для разных значений")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);

    CHECK(tree.contains(50));
    CHECK(tree.contains(30));
    CHECK(tree.contains(70));
    CHECK(tree.contains(20));
    CHECK(tree.contains(40));

    CHECK_FALSE(tree.contains(10));
    CHECK_FALSE(tree.contains(35));
    CHECK_FALSE(tree.contains(60));
    CHECK_FALSE(tree.contains(100));
    CHECK_FALSE(tree.contains(-1));
}

TEST_CASE("BST: size учитывает дубликаты")
{
    BinaryTree tree;

    tree.insert(5);
    tree.insert(5);
    tree.insert(5);

    CHECK(tree.size() == 3);
    CHECK(tree.unique_size() == 1);
    CHECK(tree.contains(5));
}

TEST_CASE("BST: unique_size и size на разных значениях")
{
    BinaryTree tree;

    tree.insert(10);
    tree.insert(5);
    tree.insert(15);
    tree.insert(5);
    tree.insert(10);

    CHECK(tree.unique_size() == 3);
    CHECK(tree.size() == 5);
}

TEST_CASE("BST: вставка по возрастанию")
{
    BinaryTree tree;

    for(int i = 1; i <= 10; i++){
        tree.insert(i);
    }

    CHECK(tree.size() == 10);
    CHECK(tree.unique_size() == 10);

    for(int i = 1; i <= 10; i++){
        CHECK(tree.contains(i));
    }
}

TEST_CASE("BST: вставка по убыванию")
{
    BinaryTree tree;

    for(int i = 10; i >= 1; i--){
        tree.insert(i);
    }

    CHECK(tree.size() == 10);
    CHECK(tree.unique_size() == 10);

    for(int i = 1; i <= 10; i++){
        CHECK(tree.contains(i));
    }
}

TEST_CASE("BST: удаление листа")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);

    tree.erase(30);

    CHECK_FALSE(tree.contains(30));
    CHECK(tree.contains(50));
    CHECK(tree.contains(70));
    CHECK(tree.size() == 2);
    CHECK(tree.unique_size() == 2);
}

TEST_CASE("BST: удаление узла только с левым ребёнком")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(20);

    tree.erase(30);

    CHECK_FALSE(tree.contains(30));
    CHECK(tree.contains(20));
    CHECK(tree.contains(50));
    CHECK(tree.size() == 2);
}

TEST_CASE("BST: удаление узла только с правым ребёнком")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(40);

    tree.erase(30);

    CHECK_FALSE(tree.contains(30));
    CHECK(tree.contains(40));
    CHECK(tree.contains(50));
    CHECK(tree.size() == 2);
}

TEST_CASE("BST: удаление уменьшает count у дубликата")
{
    BinaryTree tree;

    tree.insert(5);
    tree.insert(5);
    tree.insert(5);

    CHECK(tree.size() == 3);
    CHECK(tree.unique_size() == 1);

    tree.erase(5);
    CHECK(tree.size() == 2);
    CHECK(tree.unique_size() == 1);
    CHECK(tree.contains(5));

    tree.erase(5);
    CHECK(tree.size() == 1);
    CHECK(tree.contains(5));

    tree.erase(5);
    CHECK(tree.size() == 0);
    CHECK(tree.unique_size() == 0);
    CHECK_FALSE(tree.contains(5));
}

TEST_CASE("BST: erase на пустом не падает")
{
    BinaryTree tree;

    tree.erase(1);
    tree.erase(-5);
    tree.erase(100);

    CHECK(tree.isEmpty());
    CHECK(tree.size() == 0);
}

TEST_CASE("BST: erase отсутствующего значения")
{
    BinaryTree tree;

    tree.insert(10);
    tree.insert(5);
    tree.insert(15);

    tree.erase(100);
    tree.erase(-1);

    CHECK(tree.size() == 3);
    CHECK(tree.unique_size() == 3);
    CHECK(tree.contains(10));
    CHECK(tree.contains(5));
    CHECK(tree.contains(15));
}

TEST_CASE("BST: удаление корня без детей")
{
    BinaryTree tree;

    tree.insert(42);
    tree.erase(42);

    CHECK(tree.isEmpty());
    CHECK(tree.size() == 0);
}

TEST_CASE("BST: после erase можно снова вставлять")
{
    BinaryTree tree;

    tree.insert(10);
    tree.insert(5);
    tree.erase(10);

    tree.insert(10);
    tree.insert(15);

    CHECK(tree.contains(10));
    CHECK(tree.contains(5));
    CHECK(tree.contains(15));
    CHECK(tree.size() == 3);
    CHECK(tree.unique_size() == 3);
}

TEST_CASE("BST: удаление узла с двумя детьми")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);

    tree.erase(50);

    CHECK_FALSE(tree.contains(50));
    CHECK(tree.contains(20));
    CHECK(tree.contains(30));
    CHECK(tree.contains(40));
    CHECK(tree.contains(60));
    CHECK(tree.contains(70));
    CHECK(tree.contains(80));
    CHECK(tree.size() == 6);
    CHECK(tree.unique_size() == 6);
}

TEST_CASE("BST: successor с правым ребёнком")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(80);
    tree.insert(60);
    tree.insert(90);
    tree.insert(55);
    tree.insert(58);
    tree.insert(57);

    tree.erase(50);

    CHECK_FALSE(tree.contains(50));
    CHECK(tree.contains(30));
    CHECK(tree.contains(55));
    CHECK(tree.contains(57));
    CHECK(tree.contains(58));
    CHECK(tree.contains(60));
    CHECK(tree.contains(80));
    CHECK(tree.contains(90));
    CHECK(tree.size() == 7);
    CHECK(tree.unique_size() == 7);
}

TEST_CASE("BST: удаление с двумя детьми и дубликатами successor")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(70);
    tree.insert(70);
    tree.insert(20);

    CHECK(tree.size() == 6);
    CHECK(tree.unique_size() == 4);

    tree.erase(50);

    CHECK_FALSE(tree.contains(50));
    CHECK(tree.contains(20));
    CHECK(tree.contains(30));
    CHECK(tree.contains(70));
    CHECK(tree.size() == 5);
    CHECK(tree.unique_size() == 3);
}

TEST_CASE("BST: удаление корня с двумя детьми, затем повторно")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);

    tree.erase(50);
    CHECK_FALSE(tree.contains(50));
    CHECK(tree.size() == 2);

    tree.erase(70);
    CHECK_FALSE(tree.contains(70));
    CHECK(tree.contains(30));
    CHECK(tree.size() == 1);

    tree.erase(30);
    CHECK(tree.isEmpty());
    CHECK(tree.size() == 0);
}

TEST_CASE("BST: подряд удаляем корень, пока дерево не опустеет")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);

    tree.erase(50);
    CHECK(tree.size() == 6);

    tree.erase(60);
    CHECK(tree.size() == 5);

    tree.erase(70);
    CHECK(tree.size() == 4);

    CHECK_FALSE(tree.contains(50));
    CHECK_FALSE(tree.contains(60));
    CHECK_FALSE(tree.contains(70));
    CHECK(tree.contains(20));
    CHECK(tree.contains(80));
}

TEST_CASE("BST: полное удаление всех элементов")
{
    BinaryTree tree;

    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);
    tree.insert(60);
    tree.insert(80);

    tree.erase(20);
    tree.erase(30);
    tree.erase(40);
    tree.erase(50);
    tree.erase(60);
    tree.erase(70);
    tree.erase(80);

    CHECK(tree.isEmpty());
    CHECK(tree.size() == 0);
    CHECK(tree.unique_size() == 0);
    CHECK_FALSE(tree.contains(20));
    CHECK_FALSE(tree.contains(80));
}