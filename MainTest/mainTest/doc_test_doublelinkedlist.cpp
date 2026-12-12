#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "doublelinkedlist.h"

#include <string>
#include <vector>

TEST_CASE("DLL: пустой список") {
    DoubleLinkedList list;

    CHECK(list.isEmpty());
    CHECK(list.getSize() == 0);
    CHECK(list.maxElement() == "");
    CHECK_FALSE(list.isOrdered());
    CHECK(list.concatenate() == "");

    std::string v = "x";
    CHECK(list.find(v) == -1);
    CHECK(list.getValueAt(0) == "");
    CHECK(list.getValueAt(-1) == "");
    CHECK_FALSE(list.setValueAt(0, v));

    list.swapAt(0);
    list.sort();
    list.clear();

    CHECK(list.isEmpty());
    CHECK(list.getSize() == 0);
}

TEST_CASE("DLL: добавление в конец и чтение по индексу") {
    DoubleLinkedList list;

    std::string a = "alpha";
    std::string b = "beta";
    std::string c = "gamma";

    list.addToEnd(a);
    list.addToEnd(b);
    list.addToEnd(c);

    CHECK_FALSE(list.isEmpty());
    CHECK(list.getSize() == 3);

    CHECK(list.getValueAt(0) == "alpha");
    CHECK(list.getValueAt(1) == "beta");
    CHECK(list.getValueAt(2) == "gamma");

    CHECK(list.getValueAt(3) == "");
    CHECK(list.getValueAt(100) == "");
    CHECK(list.getValueAt(-1) == "");
}

TEST_CASE("DLL: setValueAt") {
    DoubleLinkedList list;

    std::string a = "one";
    std::string b = "two";
    std::string c = "three";
    list.addToEnd(a);
    list.addToEnd(b);
    list.addToEnd(c);

    std::string changed = "TWO";
    CHECK(list.setValueAt(1, changed));
    CHECK(list.getValueAt(1) == "TWO");
    CHECK(list.getSize() == 3);

    CHECK_FALSE(list.setValueAt(-1, changed));
    CHECK_FALSE(list.setValueAt(3, changed));
    CHECK_FALSE(list.setValueAt(100, changed));

    CHECK(list.getValueAt(1) == "TWO");
    CHECK(list.getValueAt(0) == "one");
    CHECK(list.getValueAt(2) == "three");
}

TEST_CASE("DLL: find возвращает первое вхождение") {
    DoubleLinkedList list;

    for(const char* s : {"a", "b", "c", "b", "a"}){
        std::string v = s;
        list.addToEnd(v);
    }

    std::string probe_b = "b";
    std::string probe_a = "a";
    std::string probe_z = "z";

    CHECK(list.find(probe_b) == 1);
    CHECK(list.find(probe_a) == 0);
    CHECK(list.find(probe_z) == -1);
}

TEST_CASE("DLL: maxElement") {
    DoubleLinkedList list;

    for(const char* s : {"apple", "zebra", "banana", "mango"}){
        std::string v = s;
        list.addToEnd(v);
    }

    CHECK(list.maxElement() == "zebra");
}

TEST_CASE("DLL: maxElement из одного элемента") {
    DoubleLinkedList list;
    std::string v = "only";
    list.addToEnd(v);
    CHECK(list.maxElement() == "only");
}

TEST_CASE("DLL: isOrdered") {
    DoubleLinkedList empty;
    CHECK_FALSE(empty.isOrdered());

    DoubleLinkedList single;
    std::string s1 = "x";
    single.addToEnd(s1);
    CHECK(single.isOrdered());

    DoubleLinkedList asc;
    for(const char* s : {"a", "b", "c"}){
        std::string v = s;
        asc.addToEnd(v);
    }
    CHECK(asc.isOrdered());

    DoubleLinkedList desc;
    for(const char* s : {"c", "b", "a"}){
        std::string v = s;
        desc.addToEnd(v);
    }
    CHECK_FALSE(desc.isOrdered());

    DoubleLinkedList mixed;
    for(const char* s : {"a", "c", "b"}){
        std::string v = s;
        mixed.addToEnd(v);
    }
    CHECK_FALSE(mixed.isOrdered());

    DoubleLinkedList equal;
    for(const char* s : {"m", "m", "m"}){
        std::string v = s;
        equal.addToEnd(v);
    }
    CHECK(equal.isOrdered());
}

TEST_CASE("DLL: swapAt переставляет соседние элементы") {
    DoubleLinkedList list;

    for(const char* s : {"a", "b", "c", "d"}){
        std::string v = s;
        list.addToEnd(v);
    }

    list.swapAt(1);
    CHECK(list.getValueAt(0) == "a");
    CHECK(list.getValueAt(1) == "c");
    CHECK(list.getValueAt(2) == "b");
    CHECK(list.getValueAt(3) == "d");
    CHECK(list.getSize() == 4);

    list.swapAt(0);
    CHECK(list.getValueAt(0) == "c");
    CHECK(list.getValueAt(1) == "a");
    CHECK(list.getValueAt(2) == "b");
    CHECK(list.getValueAt(3) == "d");

    list.swapAt(3);
    CHECK(list.getSize() == 4);
    CHECK(list.getValueAt(3) == "d");

    list.swapAt(-1);
    list.swapAt(100);
    CHECK(list.getSize() == 4);
}

TEST_CASE("DLL: swapAt сохраняет корректность обхода") {
    DoubleLinkedList list;

    for (const char* s : {"1", "2", "3"}) {
        std::string v = s;
        list.addToEnd(v);
    }

    list.swapAt(1);
    CHECK(list.concatenate() == "132");

    list.swapAt(0);
    CHECK(list.concatenate() == "312");

    list.swapAt(1);
    CHECK(list.concatenate() == "321");
}

TEST_CASE("DLL: sort упорядочивает по убыванию") {
    DoubleLinkedList list;

    for(const char* s : {"banana", "apple", "cherry", "date"}){
        std::string v = s;
        list.addToEnd(v);
    }

    list.sort();

    std::vector<std::string> got;
    for (int i = 0; i < list.getSize(); ++i) {
        got.push_back(list.getValueAt(i));
    }

    std::vector<std::string> expected = {"date", "cherry", "banana", "apple"};
    CHECK(got == expected);
    CHECK(list.getSize() == 4);

    CHECK_FALSE(list.isOrdered());
}

TEST_CASE("DLL: sort на пустом и одиночном списке") {
    DoubleLinkedList empty;
    empty.sort();
    CHECK(empty.isEmpty());

    DoubleLinkedList one;
    std::string v = "x";
    one.addToEnd(v);
    one.sort();
    CHECK(one.getSize() == 1);
    CHECK(one.getValueAt(0) == "x");
}

TEST_CASE("DLL: concatenate") {
    DoubleLinkedList list;

    for (const char* s : {"a", "b", "c"}) {
        std::string v = s;
        list.addToEnd(v);
    }
    CHECK(list.concatenate() == "abc");
    CHECK(list.getSize() == 3);
}

TEST_CASE("DLL: connect двух непустых списков") {
    DoubleLinkedList a;
    DoubleLinkedList b;

    for(const char* s : {"a", "b"}){
        std::string v = s;
        a.addToEnd(v);
    }
    for(const char* s : {"x", "y"}){
        std::string v = s;
        b.addToEnd(v);
    }

    a.connect(b);

    CHECK(a.getSize() == 4);
    CHECK(a.getValueAt(0) == "a");
    CHECK(a.getValueAt(1) == "b");
    CHECK(a.getValueAt(2) == "x");
    CHECK(a.getValueAt(3) == "y");

    CHECK(b.isEmpty());
    CHECK(b.getSize() == 0);
}

TEST_CASE("DLL: connect с пустым other") {
    DoubleLinkedList a;
    DoubleLinkedList empty;

    std::string v = "a";
    a.addToEnd(v);
    a.connect(empty);

    CHECK(a.getSize() == 1);
    CHECK(a.getValueAt(0) == "a");
    CHECK(empty.isEmpty());
}

TEST_CASE("DLL: connect в пустой this") {
    DoubleLinkedList empty;
    DoubleLinkedList b;
    for(const char* s : {"x", "y"}){
        std::string v = s;
        b.addToEnd(v);
    }

    empty.connect(b);

    CHECK(empty.getSize() == 2);
    CHECK(empty.getValueAt(0) == "x");
    CHECK(empty.getValueAt(1) == "y");
    CHECK(b.isEmpty());
}

TEST_CASE("DLL: getTailList возвращает копию без первого") {
    DoubleLinkedList list;
    for(const char* s : {"a", "b", "c"}){
        std::string v = s;
        list.addToEnd(v);
    }

    DoubleLinkedList tail = list.getTailList();

    CHECK(tail.getSize() == 2);
    CHECK(tail.getValueAt(0) == "b");
    CHECK(tail.getValueAt(1) == "c");

    CHECK(list.getSize() == 3);
    CHECK(list.getValueAt(0) == "a");
}

TEST_CASE("DLL: getTailList на пустом и одиночном") {
    DoubleLinkedList empty;
    DoubleLinkedList t0 = empty.getTailList();
    CHECK(t0.isEmpty());

    DoubleLinkedList one;
    std::string v = "solo";
    one.addToEnd(v);
    DoubleLinkedList t1 = one.getTailList();
    CHECK(t1.isEmpty());

    CHECK(one.getSize() == 1);
    CHECK(one.getValueAt(0) == "solo");
}

TEST_CASE("DLL: clear") {
    DoubleLinkedList list;
    for(const char* s : {"a", "b", "c"}){
        std::string v = s;
        list.addToEnd(v);
    }

    list.clear();
    CHECK(list.isEmpty());
    CHECK(list.getSize() == 0);
    CHECK(list.concatenate() == "");


    std::string v = "z";
    list.addToEnd(v);
    CHECK(list.getSize() == 1);
    CHECK(list.getValueAt(0) == "z");
}

TEST_CASE("DLL: move-конструктор") {
    DoubleLinkedList src;
    for(const char* s : {"a", "b"}){
        std::string v = s;
        src.addToEnd(v);
    }

    DoubleLinkedList dst(std::move(src));

    CHECK(dst.getSize() == 2);
    CHECK(dst.getValueAt(0) == "a");
    CHECK(dst.getValueAt(1) == "b");

    CHECK(src.isEmpty());
    CHECK(src.getSize() == 0);
}

TEST_CASE("DLL: move-присваивание") {
    DoubleLinkedList src;
    for(const char* s : {"x", "y", "z"}){
        std::string v = s;
        src.addToEnd(v);
    }

    DoubleLinkedList dst;
    std::string old = "old";
    dst.addToEnd(old);

    dst = std::move(src);

    CHECK(dst.getSize() == 3);
    CHECK(dst.getValueAt(0) == "x");
    CHECK(dst.getValueAt(2) == "z");

    CHECK(src.isEmpty());
}

TEST_CASE("DLL: self move-assignment безопасен") {
    DoubleLinkedList list;
    std::string v = "v";
    list.addToEnd(v);

    DoubleLinkedList& ref = list;
    list = std::move(ref);

    CHECK(list.getSize() == 1);
    CHECK(list.getValueAt(0) == "v");
}

TEST_CASE("DLL: сквозной сценарий") {
    DoubleLinkedList list;

    for(const char* s : {"c", "a", "b"}){
        std::string v = s;
        list.addToEnd(v);
    }

    CHECK_FALSE(list.isOrdered());

    list.sort();
    CHECK(list.concatenate() == "cba");

    list.swapAt(0);
    CHECK(list.concatenate() == "bca");

    std::string target = "c";
    CHECK(list.find(target) == 1);

    std::string newVal = "z";
    CHECK(list.setValueAt(2, newVal));
    CHECK(list.maxElement() == "z");
    CHECK(list.concatenate() == "bcz");
}
