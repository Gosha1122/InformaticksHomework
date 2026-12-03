#include "bucked.cpp"

template <typename T>
long long hashing(T key);

long long hashing(int key);

template <typename T1, typename T2>
class Map
{
public:
    Map();
    ~Map();

    void insert(T1 key, T2 value);
    void erase(T1 key);
    T2 get(T1 key);
    void update(T1 key, T2 value);
    bool contains(T1 key);
    void clear();
    int size();

private:
    std::vector<Bucked<T2>> bucks;
    int count_elements = 0;
    int count_buckeds = 0;

    void reHeshing();
};

template<typename T1, typename T2>
Map<T1, T2>::Map()
{
    count_buckeds = 8;
    bucks.resize(count_buckeds);
    count_elements = 0;
}

template<typename T1, typename T2>
Map<T1, T2>::~Map()
{

}

template<typename T1, typename T2>
void Map<T1, T2>::insert(T1 key, T2 value)
{
    long long hash = hashing(key);
    if((double)(count_elements + 1) / count_buckeds > 1.0){
        reHeshing();
    }
    bucks[hash % count_buckeds].insert(hash, value);
    count_elements++;
}

template<typename T1, typename T2>
void Map<T1, T2>::erase(T1 key)
{
    long long hash = hashing(key);
    bucks[hash % count_buckeds].erase(hash);
    count_elements--;
}

template<typename T1, typename T2>
T2 Map<T1, T2>::get(T1 key)
{
    long long hash = hashing(key);
    T2* t = bucks[hash % count_buckeds].find(hash);
    if(t == nullptr){
        throw std::out_of_range("Нету элемента с таким ключом");
    }
    return *t;
}

template<typename T1, typename T2>
void Map<T1, T2>::update(T1 key, T2 value)
{
    long long hash = hashing(key);
    T2* t = bucks[hash % count_buckeds].find(hash);
    if(t == nullptr){
        throw std::out_of_range("Нету элемента с таким ключом");
    }
    *t = value;
}

template<typename T1, typename T2>
bool Map<T1, T2>::contains(T1 key)
{
    long long hash = hashing(key);
    return bucks[hash % count_buckeds].find(hash) != nullptr;
}

template<typename T1, typename T2>
void Map<T1, T2>::clear()
{
    for(int i = 0; i < count_buckeds; i++){
        bucks[i].clear();
    }
    bucks.clear();
    count_buckeds = 8;
    bucks.resize(count_buckeds);
    count_elements = 0;
}

template<typename T1, typename T2>
int Map<T1, T2>::size()
{
    return count_elements;
}

template<typename T1, typename T2>
void Map<T1, T2>::reHeshing()
{
    std::vector<std::pair<long long, T2>> elements;
    for(int i = 0; i < count_buckeds; i++){
        std::vector<std::pair<long long, T2>> t = bucks[i].extractAll();
        elements.insert(elements.end(), t.begin(), t.end());
    }
    count_buckeds *= 2;
    bucks.clear();
    bucks.resize(count_buckeds);
    for(size_t i = 0; i < elements.size(); i++){
        bucks[elements[i].first % count_buckeds].insert(elements[i].first, elements[i].second);
    }
}

long long hashing(int key){
    return key;
}