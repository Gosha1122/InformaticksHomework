#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
//#include "bucked.cpp"
#include "map.cpp"

#include <string>
#include <vector>
#include <utility>
#include <stdexcept>

TEST_CASE("Bucked: пустой бакет")
{
    Bucked<int> b;

    CHECK(b.size() == 0);
    CHECK(b.find(1) == nullptr);
    CHECK(b.find(0) == nullptr);
    CHECK_THROWS_AS(b.erase(1), std::out_of_range);
}

TEST_CASE("Bucked: одна вставка")
{
    Bucked<int> b;

    b.insert(10, 100);

    CHECK(b.size() == 1);
    CHECK(b.find(10) != nullptr);
    CHECK(*b.find(10) == 100);
    CHECK(b.find(20) == nullptr);
}

TEST_CASE("Bucked: список из нескольких элементов")
{
    Bucked<int> b;

    b.insert(1, 10);
    b.insert(2, 20);
    b.insert(3, 30);
    b.insert(4, 40);
    b.insert(5, 50);

    CHECK(b.size() == 5);
    CHECK(*b.find(1) == 10);
    CHECK(*b.find(3) == 30);
    CHECK(*b.find(5) == 50);
    CHECK(b.find(6) == nullptr);
}

TEST_CASE("Bucked: дубликат ключа в списке")
{
    Bucked<int> b;

    b.insert(1, 10);

    CHECK_THROWS_AS(b.insert(1, 20), std::invalid_argument);
    CHECK(b.size() == 1);
    CHECK(*b.find(1) == 10);
}

TEST_CASE("Bucked: erase в списке")
{
    Bucked<int> b;

    b.insert(1, 10);
    b.insert(2, 20);
    b.insert(3, 30);

    b.erase(2);

    CHECK(b.size() == 2);
    CHECK(b.find(2) == nullptr);
    CHECK(*b.find(1) == 10);
    CHECK(*b.find(3) == 30);
}

TEST_CASE("Bucked: erase первого элемента в списке")
{
    Bucked<int> b;

    b.insert(1, 10);
    b.insert(2, 20);
    b.insert(3, 30);

    b.erase(1);

    CHECK(b.size() == 2);
    CHECK(b.find(1) == nullptr);
    CHECK(*b.find(2) == 20);
    CHECK(*b.find(3) == 30);
}

TEST_CASE("Bucked: erase несуществующего в списке")
{
    Bucked<int> b;

    b.insert(1, 10);
    b.insert(2, 20);

    CHECK_THROWS_AS(b.erase(3), std::out_of_range);
    CHECK(b.size() == 2);
}

TEST_CASE("Bucked: 8 элементов переводят в дерево")
{
    Bucked<int> b;

    for(int i = 1; i <= 8; i++){
        b.insert(i, i * 10);
    }

    CHECK(b.size() == 8);

    for(int i = 1; i <= 8; i++){
        CHECK(b.find(i) != nullptr);
        CHECK(*b.find(i) == i * 10);
    }
}

TEST_CASE("Bucked: дерево, вставка и поиск")
{
    Bucked<int> b;

    for(int i = 1; i <= 8; i++){
        b.insert(i * 10, i);
    }

    b.insert(25, 999);

    CHECK(b.size() == 9);
    CHECK(*b.find(25) == 999);
    CHECK(*b.find(30) == 3);
    CHECK(b.find(35) == nullptr);
}

TEST_CASE("Bucked: дубликат ключа в дереве")
{
    Bucked<int> b;

    for(int i = 1; i <= 8; i++){
        b.insert(i, i);
    }

    CHECK_THROWS_AS(b.insert(5, 1000), std::invalid_argument);
    CHECK(b.size() == 8);
    CHECK(*b.find(5) == 5);
}

TEST_CASE("Bucked: erase в дереве")
{
    Bucked<int> b;

    for(int i = 1; i <= 8; i++){
        b.insert(i, i * 10);
    }

    b.erase(4);

    CHECK(b.size() == 7);
    CHECK(b.find(4) == nullptr);
    CHECK(*b.find(1) == 10);
    CHECK(*b.find(8) == 80);
}

TEST_CASE("Bucked: erase узла с двумя детьми в дереве")
{
    Bucked<int> b;

    b.insert(5, 50);
    b.insert(3, 30);
    b.insert(7, 70);
    b.insert(1, 10);
    b.insert(4, 40);
    b.insert(6, 60);
    b.insert(8, 80);
    b.insert(2, 20);

    b.erase(5);

    CHECK(b.size() == 7);
    CHECK(b.find(5) == nullptr);

    for(int i = 1; i <= 8; i++){
        if(i != 5){
            CHECK(b.find(i) != nullptr);
        }
    }
}

TEST_CASE("Bucked: erase несуществующего в дереве")
{
    Bucked<int> b;

    for(int i = 1; i <= 8; i++){
        b.insert(i, i);
    }

    CHECK_THROWS_AS(b.erase(100), std::out_of_range);
    CHECK(b.size() == 8);
}

TEST_CASE("Bucked: erase возвращает в список при count < 6")
{
    Bucked<int> b;

    for(int i = 1; i <= 8; i++){
        b.insert(i, i);
    }

    b.erase(1);
    b.erase(2);
    b.erase(3);

    CHECK(b.size() == 5);

    b.insert(100, 1000);

    CHECK(b.size() == 6);
    CHECK(*b.find(100) == 1000);
}

TEST_CASE("Bucked: повторный переход в дерево после возврата в список")
{
    Bucked<int> b;

    for(int i = 1; i <= 8; i++){
        b.insert(i, i);
    }
    b.erase(1);
    b.erase(2);
    b.erase(3);

    for(int i = 100; i <= 102; i++){
        b.insert(i, i);
    }

    CHECK(b.size() == 8);
    CHECK(*b.find(100) == 100);
    CHECK(*b.find(102) == 102);
    CHECK(*b.find(4) == 4);
}

TEST_CASE("Bucked: extractAll в режиме списка")
{
    Bucked<int> b;

    b.insert(3, 30);
    b.insert(1, 10);
    b.insert(2, 20);

    std::vector<std::pair<long long, int>> res = b.extractAll();

    CHECK(res.size() == 3);
    CHECK(res[0].first == 3);
    CHECK(res[1].first == 1);
    CHECK(res[2].first == 2);
    CHECK(b.size() == 0);
}

TEST_CASE("Bucked: extractAll в режиме дерева")
{
    Bucked<int> b;

    b.insert(5, 50);
    b.insert(3, 30);
    b.insert(7, 70);
    b.insert(1, 10);
    b.insert(4, 40);
    b.insert(6, 60);
    b.insert(8, 80);
    b.insert(2, 20);

    std::vector<std::pair<long long, int>> res = b.extractAll();

    CHECK(res.size() == 8);
    for(int i = 0; i < 8; i++){
        CHECK(res[i].first == i + 1);
        CHECK(res[i].second == (i + 1) * 10);
    }
    CHECK(b.size() == 0);
}

TEST_CASE("Bucked: extractAll опустошает бакет")
{
    Bucked<int> b;

    b.insert(1, 10);
    b.insert(2, 20);

    b.extractAll();

    CHECK(b.size() == 0);
    CHECK(b.find(1) == nullptr);
    CHECK(b.find(2) == nullptr);

    b.insert(5, 50);
    CHECK(b.size() == 1);
    CHECK(*b.find(5) == 50);
}

TEST_CASE("Bucked: extractAll пустого бакета")
{
    Bucked<int> b;

    std::vector<std::pair<long long, int>> res = b.extractAll();

    CHECK(res.size() == 0);
    CHECK(b.size() == 0);
}

TEST_CASE("Bucked: clear в режиме списка")
{
    Bucked<int> b;

    b.insert(1, 10);
    b.insert(2, 20);
    b.insert(3, 30);

    b.clear();

    CHECK(b.size() == 0);
    CHECK(b.find(1) == nullptr);
}

TEST_CASE("Bucked: clear в режиме дерева")
{
    Bucked<int> b;

    for(int i = 1; i <= 10; i++){
        b.insert(i, i);
    }

    b.clear();

    CHECK(b.size() == 0);
    CHECK(b.find(1) == nullptr);
    CHECK(b.find(10) == nullptr);
}

TEST_CASE("Bucked: значения строки")
{
    Bucked<std::string> b;

    b.insert(1, "one");
    b.insert(2, "two");
    b.insert(3, "three");

    CHECK(b.size() == 3);
    CHECK(*b.find(1) == "one");
    CHECK(*b.find(3) == "three");

    b.erase(2);
    CHECK(b.size() == 2);
    CHECK(b.find(2) == nullptr);
}

TEST_CASE("Map: пустая карта")
{
    Map<int, int> m;

    CHECK(m.size() == 0);
    CHECK_FALSE(m.contains(1));
    CHECK_FALSE(m.contains(0));
    CHECK_THROWS_AS(m.get(1), std::out_of_range);
    CHECK_THROWS_AS(m.update(1, 100), std::out_of_range);
    CHECK_THROWS_AS(m.erase(1), std::out_of_range);
}

TEST_CASE("Map: одна вставка")
{
    Map<int, int> m;

    m.insert(1, 100);

    CHECK(m.size() == 1);
    CHECK(m.contains(1));
    CHECK(m.get(1) == 100);
}

TEST_CASE("Map: несколько вставок")
{
    Map<int, int> m;

    m.insert(1, 10);
    m.insert(2, 20);
    m.insert(3, 30);
    m.insert(100, 1000);

    CHECK(m.size() == 4);
    CHECK(m.contains(1));
    CHECK(m.contains(100));
    CHECK(m.get(1) == 10);
    CHECK(m.get(100) == 1000);
    CHECK_FALSE(m.contains(50));
}

TEST_CASE("Map: update существующего")
{
    Map<int, int> m;

    m.insert(1, 100);
    m.insert(2, 200);

    m.update(1, 999);

    CHECK(m.get(1) == 999);
    CHECK(m.get(2) == 200);
    CHECK(m.size() == 2);
}

TEST_CASE("Map: update несуществующего")
{
    Map<int, int> m;

    m.insert(1, 100);

    CHECK_THROWS_AS(m.update(2, 999), std::out_of_range);
    CHECK(m.size() == 1);
    CHECK(m.get(1) == 100);
}

TEST_CASE("Map: get несуществующего")
{
    Map<int, int> m;

    m.insert(1, 100);

    CHECK_THROWS_AS(m.get(2), std::out_of_range);
}

TEST_CASE("Map: erase существующего")
{
    Map<int, int> m;

    m.insert(1, 10);
    m.insert(2, 20);
    m.insert(3, 30);

    m.erase(2);

    CHECK(m.size() == 2);
    CHECK_FALSE(m.contains(2));
    CHECK(m.contains(1));
    CHECK(m.contains(3));
    CHECK(m.get(1) == 10);
    CHECK(m.get(3) == 30);
}

TEST_CASE("Map: erase несуществующего")
{
    Map<int, int> m;

    m.insert(1, 10);

    CHECK_THROWS_AS(m.erase(2), std::out_of_range);
    CHECK(m.size() == 1);
}

TEST_CASE("Map: дубликат ключа")
{
    Map<int, int> m;

    m.insert(1, 100);

    CHECK_THROWS_AS(m.insert(1, 200), std::invalid_argument);
    CHECK(m.size() == 1);
    CHECK(m.get(1) == 100);
}

TEST_CASE("Map: много вставок запускает rehashing")
{
    Map<int, int> m;

    for(int i = 0; i < 20; i++){
        m.insert(i, i * 10);
    }

    CHECK(m.size() == 20);
    for(int i = 0; i < 20; i++){
        CHECK(m.contains(i));
        CHECK(m.get(i) == i * 10);
    }
}

TEST_CASE("Map: rehashing сохраняет все элементы")
{
    Map<int, int> m;

    for(int i = 0; i < 50; i++){
        m.insert(i, i);
    }

    CHECK(m.size() == 50);
    for(int i = 0; i < 50; i++){
        CHECK(m.get(i) == i);
    }
}

TEST_CASE("Map: erase после rehashing")
{
    Map<int, int> m;

    for(int i = 0; i < 20; i++){
        m.insert(i, i * 10);
    }

    m.erase(5);
    m.erase(15);

    CHECK(m.size() == 18);
    CHECK_FALSE(m.contains(5));
    CHECK_FALSE(m.contains(15));
    CHECK(m.contains(0));
    CHECK(m.contains(19));
}

TEST_CASE("Map: clear")
{
    Map<int, int> m;

    for(int i = 0; i < 10; i++){
        m.insert(i, i * 10);
    }

    m.clear();

    CHECK(m.size() == 0);
    CHECK_FALSE(m.contains(0));
    CHECK_FALSE(m.contains(5));
    CHECK_FALSE(m.contains(9));
}

TEST_CASE("Map: после clear можно снова вставлять")
{
    Map<int, int> m;

    m.insert(1, 100);
    m.insert(2, 200);
    m.clear();

    m.insert(3, 300);

    CHECK(m.size() == 1);
    CHECK(m.contains(3));
    CHECK(m.get(3) == 300);
}

TEST_CASE("Map: отрицательные ключи")
{
    Map<int, int> m;

    m.insert(-1, 100);
    m.insert(-2, 200);
    m.insert(0, 300);

    CHECK(m.size() == 3);
    CHECK(m.contains(-1));
    CHECK(m.contains(-2));
    CHECK(m.contains(0));
    CHECK(m.get(-1) == 100);
    CHECK(m.get(-2) == 200);
    CHECK(m.get(0) == 300);
}

TEST_CASE("Map: значения строки")
{
    Map<int, std::string> m;

    m.insert(1, "one");
    m.insert(2, "two");
    m.insert(3, "three");

    CHECK(m.size() == 3);
    CHECK(m.get(1) == "one");
    CHECK(m.get(2) == "two");
    CHECK(m.get(3) == "three");

    m.update(2, "TWO");
    CHECK(m.get(2) == "TWO");

    m.erase(1);
    CHECK(m.size() == 2);
    CHECK_FALSE(m.contains(1));
    CHECK(m.get(2) == "TWO");
}

TEST_CASE("Map: строка, много элементов с rehashing")
{
    Map<int, std::string> m;

    for(int i = 0; i < 20; i++){
        m.insert(i, "value_" + std::to_string(i));
    }

    CHECK(m.size() == 20);
    for(int i = 0; i < 20; i++){
        CHECK(m.get(i) == "value_" + std::to_string(i));
    }
}
