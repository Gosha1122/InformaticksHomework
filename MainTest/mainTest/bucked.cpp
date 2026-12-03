#include <stack>
#include <vector>
#include <stdexcept>
#include <utility>

template <typename K, typename V>
class Bucked
{
public:
    Bucked();
    ~Bucked();

    struct Node{
        Node* next = nullptr;
        Node* left = nullptr;
        Node* right = nullptr;
        K key;
        V value;

        Node(){}
        Node(K key, V value);
    };

    void insert(K key, V value);
    V* find(K key);
    void erase(K key);
    std::vector<std::pair<K, V>> extractAll();
    void clear();
    int size();


private:
    Node* root = nullptr;
    int count = 0;
    bool isTree = false;

    void toList();
    void toTree();

    void addToStack(Node* n, std::stack<Node*>& st);
};


template<typename K, typename V>
Bucked<K, V>::Bucked()
{

}

template<typename K, typename V>
Bucked<K, V>::~Bucked()
{
    clear();
}

template<typename K, typename V>
void Bucked<K, V>::insert(K key, V value)
{
    if(root == nullptr){
        root = new Node(key, value);
        ++count;
        return;
    }

    if(!isTree){
        Node* n = root;

        while(true){
            if(n->key == key){
                throw std::invalid_argument("Элемент уже есть");
            }
            if(n->next == nullptr){
                break;
            }
            n = n->next;
        }

        n->next = new Node(key, value);
        ++count;

        if(count >= 8){
            toTree();
        }
        return;
    }

    Node* n = root;
    bool isRight = false;

    while(true){
        if(n->key < key){
            isRight = true;
            if(n->right == nullptr) break;
            n = n->right;
        }else if(key < n->key){
            isRight = false;
            if(n->left == nullptr) break;
            n = n->left;
        }else{
            throw std::invalid_argument("Элемент уже есть");
        }
    }

    if(isRight){
        n->right = new Node(key, value);
    }else{
        n->left = new Node(key, value);
    }

    ++count;
}

template<typename K, typename V>
V* Bucked<K, V>::find(K key)
{
    Node* n = root;
    if(!isTree){
        while(n != nullptr){
            if(n->key == key) return &n->value;
            n = n->next;
        }
        return nullptr;
    }else{
        while(n != nullptr){
            if(n->key < key){
                n = n->right;
            }else if(key < n->key){
                n = n->left;
            }else{
                return &n->value;
            }
        }
        return nullptr;
    }
}

template<typename K, typename V>
void Bucked<K, V>::erase(K key)
{
    if(root == nullptr){
        throw std::out_of_range("Бакет пуст, элемент не найден");
    }

    if(!isTree){
        if(root->key == key){
            Node* t = root;
            root = root->next;
            delete t;
            --count;
            return;
        }

        Node* n = root;
        while(n->next != nullptr && n->next->key != key){
            n = n->next;
        }
        if(n->next == nullptr){
            throw std::out_of_range("Элемент не найден");
        }

        Node* t = n->next;
        n->next = t->next;
        delete t;
        --count;
    }else{
        Node* parent = nullptr;
        Node* curr = root;

        while(curr != nullptr && curr->key != key){
            parent = curr;
            if(key < curr->key){
                curr = curr->left;
            }else{
                curr = curr->right;
            }
        }

        if(curr == nullptr){
            throw std::out_of_range("Элемент не найден");
        }

        if(curr->left != nullptr && curr->right != nullptr){
            Node* par = curr;
            Node* right = curr->right;
            while (right->left != nullptr) {
                par = right;
                right = right->left;
            }

            curr->key = right->key;
            curr->value = right->value;

            parent = par;
            curr = right;
        }

        Node* child = (curr->left != nullptr) ? curr->left : curr->right;

        if(parent == nullptr){
            root = child;
        }else if(parent->left == curr) {
            parent->left = child;
        }else{
            parent->right = child;
        }

        delete curr;
        --count;

        if(count < 6){
            toList();
        }
    }
}

template<typename K, typename V>
std::vector<std::pair<K, V>> Bucked<K, V>::extractAll()
{
    std::vector<std::pair<K, V>> res;

    if(!isTree){
        Node* curr = root;
        while(curr != nullptr){
            res.push_back({curr->key, curr->value});
            curr = curr->next;
        }
    }else{
        std::stack<Node*> st;
        Node* curr = root;
        while(curr != nullptr || !st.empty()){
            while(curr != nullptr){
                st.push(curr);
                curr = curr->left;
            }
            curr = st.top();
            st.pop();
            res.push_back({curr->key, curr->value});
            curr = curr->right;
        }
    }

    clear();
    return res;
}

template<typename K, typename V>
void Bucked<K, V>::clear()
{
    if(!isTree){
        Node* curr = root;
        while(curr != nullptr){
            Node* t = curr->next;
            delete curr;
            curr = t;
        }
    }else if(root != nullptr){
        std::stack<Node*> st;
        st.push(root);
        while(!st.empty()){
            Node* curr = st.top();
            st.pop();
            if(curr->left != nullptr) st.push(curr->left);
            if(curr->right != nullptr) st.push(curr->right);
            delete curr;
        }
    }
    root = nullptr;
    count = 0;
    isTree = false;
}

template<typename K, typename V>
int Bucked<K, V>::size()
{
    return count;
}

template<typename K, typename V>
void Bucked<K, V>::toList()
{
    if(!isTree || root == nullptr){
        isTree = false;
        return;
    }

    std::stack<Node*> st;
    Node* curr = root;

    Node* head = nullptr;
    Node* tail = nullptr;

    while(curr != nullptr || !st.empty()){
        while(curr != nullptr){
            st.push(curr);
            curr = curr->left;
        }

        curr = st.top();
        st.pop();

        Node* next = curr->right;

        curr->left = nullptr;
        curr->right = nullptr;
        curr->next = nullptr;

        if(head == nullptr){
            head = tail = curr;
        }else{
            tail->next = curr;
            tail = curr;
        }

        curr = next;
    }

    root = head;
    isTree = false;
}

template<typename K, typename V>
void Bucked<K, V>::toTree()
{
    if(isTree || root == nullptr) return;

    Node* n = root;
    root = nullptr;

    while(n != nullptr){
        Node* next = n->next;
        n->left = nullptr;
        n->right = nullptr;
        n->next = nullptr;

        if(root == nullptr){
            root = n;
        }else{
            Node* treeCurr = root;
            while(true){
                if(treeCurr->key < n->key){
                    if(treeCurr->right == nullptr){
                        treeCurr->right = n;
                        break;
                    }
                    treeCurr = treeCurr->right;
                }else{
                    if(treeCurr->left == nullptr){
                        treeCurr->left = n;
                        break;
                    }
                    treeCurr = treeCurr->left;
                }
            }
        }
        n = next;
    }

    isTree = true;
}

template<typename K, typename V>
void Bucked<K, V>::addToStack(Node *n, std::stack<Node *> &st)
{
    if(n->left != nullptr){
        addToStack(n->left, st);
    }
    if(n->right != nullptr){
        addToStack(n->right, st);
    }
    st.push(n);
}

template<typename K, typename V>
Bucked<K, V>::Node::Node(K key, V value)
{
    this->key = key;
    this->value = value;
}