// #ifndef BUCKED_H
// #define BUCKED_H

// #include <stack>
// #include <vector>
// #include <stdexcept>
// #include <utility>

// template <typename T>
// class Bucked
// {
// public:
//     Bucked();
//     ~Bucked();

//     struct Node{
//         Node* next = nullptr;
//         Node* left = nullptr;
//         Node* right = nullptr;
//         long long key = 0;
//         T value;

//         Node(){}
//         Node(long long key, T value);
//     };

//     void insert(long long key, T value);
//     T* find(long long key);
//     void erase(long long key);
//     std::vector<std::pair<long long, T>> extractAll();
//     void clear();
//     int size();


// private:
//     Node* root = nullptr;
//     int count = 0;
//     bool isTree = false;

//     void toList();
//     void toTree();

//     void addToStack(Node* n, std::stack<Node*>& st);
// };



// #endif // BUCKED_H
