#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include "trie.h"

#include <string>
#include <vector>

TEST_CASE("Trie: пустое дерево") {
    Trie trie;

    std::string word = "apple";
    CHECK_FALSE(trie.contains(word));
    CHECK_FALSE(trie.starts_with(word));

    std::vector<std::string> words;
    trie.sorted(words);
    CHECK(words.empty());
}

TEST_CASE("Trie: вставка lvalue и поиск") {
    Trie trie;

    std::string apple = "apple";
    trie.insert(apple);

    CHECK(trie.contains(apple));
    CHECK_FALSE(trie.contains(std::string("app")));
    CHECK(trie.starts_with(std::string("app")));
    CHECK(trie.starts_with(std::string("apple")));
    CHECK_FALSE(trie.starts_with(std::string("apples")));
}

TEST_CASE("Trie: вставка rvalue") {
    Trie trie;

    trie.insert(std::string("banana"));

    CHECK(trie.contains(std::string("banana")));
    CHECK(trie.starts_with(std::string("ban")));
    CHECK_FALSE(trie.contains(std::string("ban")));
}

TEST_CASE("Trie: общие префиксы") {
    Trie trie;

    for (const char* s : {"car", "cart", "cat", "dog"}) {
        std::string word = s;
        trie.insert(word);
    }

    CHECK(trie.contains(std::string("car")));
    CHECK(trie.contains(std::string("cart")));
    CHECK(trie.contains(std::string("cat")));
    CHECK(trie.contains(std::string("dog")));

    CHECK_FALSE(trie.contains(std::string("ca")));
    CHECK_FALSE(trie.contains(std::string("do")));

    CHECK(trie.starts_with(std::string("ca")));
    CHECK(trie.starts_with(std::string("car")));
    CHECK(trie.starts_with(std::string("cart")));
    CHECK(trie.starts_with(std::string("d")));
    CHECK_FALSE(trie.starts_with(std::string("doge")));
}

TEST_CASE("Trie: sorted в лексикографическом порядке") {
    Trie trie;

    for (const char* s : {"banana", "apple", "app", "apricot", "ban"}) {
        std::string word = s;
        trie.insert(word);
    }

    std::vector<std::string> words;
    trie.sorted(words);

    std::vector<std::string> expected = {
        "app", "apple", "apricot", "ban", "banana"
    };

    CHECK(words == expected);
}

TEST_CASE("Trie: дубликаты сохраняются в sorted") {
    Trie trie;

    for (const char* s : {"a", "b", "a", "ab"}) {
        std::string word = s;
        trie.insert(word);
    }

    std::vector<std::string> words;
    trie.sorted(words);

    std::vector<std::string> expected = {"a", "a", "ab", "b"};
    CHECK(words == expected);

    CHECK(trie.contains(std::string("a")));
    CHECK(trie.contains(std::string("ab")));
    CHECK(trie.contains(std::string("b")));
}

TEST_CASE("Trie: префикс не считается целым словом") {
    Trie trie;

    std::string word = "hello";
    trie.insert(word);

    CHECK(trie.starts_with(std::string("hell")));
    CHECK_FALSE(trie.contains(std::string("hell")));
    CHECK_FALSE(trie.contains(std::string("helloo")));
    CHECK(trie.contains(std::string("hello")));
}