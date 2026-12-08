#include "trie.h"

Trie::Trie() : root(new Node()) {}

Trie::~Trie()
{
    delete root;
    root = nullptr;
}

void Trie::insert(std::string &str)
{
    Node* node = root;
    for (char c : str) {
        auto it = node->symbols.find(c);
        if (it == node->symbols.end()) {
            Node* child = new Node();
            node->symbols[c] = child;
            node = child;
        } else {
            node = it->second;
        }
    }
    node->count_words++;
    node->is_end = true;
}

bool Trie::starts_with(std::string &prefix)
{
    Node* node = root;
    for (char c : prefix) {
        auto it = node->symbols.find(c);
        if (it == node->symbols.end()) return false;
        node = it->second;
    }
    return true;
}

bool Trie::contains(std::string &word)
{
    Node* node = root;
    for (char c : word) {
        auto it = node->symbols.find(c);
        if (it == node->symbols.end()) return false;
        node = it->second;
    }
    return node->is_end;
}

void Trie::insert(std::string &&str)
{
    insert(str);
}
bool Trie::contains(std::string &&word)
{
    return contains(word);
}
bool Trie::starts_with(std::string &&prefix)
{
    return starts_with(prefix);
}

void Trie::sorted(std::vector<std::string> &words)
{
    sorted(root, words, "");
}

void Trie::sorted(Node *node, std::vector<std::string> &words, std::string str)
{
    if (node == nullptr) return;
    if (node->is_end) {
        for (int i = 0; i < node->count_words; ++i) {
            words.push_back(str);
        }
    }
    for (auto &kv : node->symbols) {
        sorted(kv.second, words, str + kv.first);
    }
}

Trie::Node::Node():is_end(false), symbols(), count(0), count_words(0) {}

Trie::Node::~Node()
{
    for (auto &kv : symbols) {
        delete kv.second;
    }
    symbols.clear();
}

Trie::Node::Node(bool is_end, std::map<char, Node*> symbols, int count): is_end(is_end), symbols(std::move(symbols)), count(count), count_words(0) {}