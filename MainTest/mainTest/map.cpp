#include <string>
#include "bucked.cpp"

template <typename T>
long long hashing(T key);

long long hashing(int key);
long long hashing(std::string key);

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
    void add(T1 key, T2 value);
    bool contains(T1 key);
    void clear();
    int size();
    std::vector<std::pair<T1, T2>> getAll();

private:
    std::vector<Bucked<T1, T2>> bucks;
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
        hash = hashing(key);
    }
    bucks[hash % count_buckeds].insert(key, value);
    count_elements++;
}

template<typename T1, typename T2>
void Map<T1, T2>::erase(T1 key)
{
    long long hash = hashing(key);
    bucks[hash % count_buckeds].erase(key);
    count_elements--;
}

template<typename T1, typename T2>
T2 Map<T1, T2>::get(T1 key)
{
    long long hash = hashing(key);
    T2* t = bucks[hash % count_buckeds].find(key);
    if(t == nullptr){
        throw std::out_of_range("Нету элемента с таким ключом");
    }
    return *t;
}

template<typename T1, typename T2>
void Map<T1, T2>::update(T1 key, T2 value)
{
    long long hash = hashing(key);
    T2* t = bucks[hash % count_buckeds].find(key);
    if(t == nullptr){
        throw std::out_of_range("Нету элемента с таким ключом");
    }
    *t = value;
}

template<typename T1, typename T2>
void Map<T1, T2>::add(T1 key, T2 value)
{
    long long hash = hashing(key);
    T2* t = bucks[hash % count_buckeds].find(key);
    if(t == nullptr){
        if((double)(count_elements + 1) / count_buckeds > 1.0){
            reHeshing();
            hash = hashing(key);
        }
        bucks[hash % count_buckeds].insert(key, value);
        count_elements++;
    }else{
        *t += value;
    }
}

template<typename T1, typename T2>
bool Map<T1, T2>::contains(T1 key)
{
    long long hash = hashing(key);
    return bucks[hash % count_buckeds].find(key) != nullptr;
}

template<typename T1, typename T2>
void Map<T1, T2>::clear()
{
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
std::vector<std::pair<T1, T2>> Map<T1, T2>::getAll()
{
    std::vector<std::pair<T1, T2>> elements;
    for(int i = 0; i < count_buckeds; i++){
        std::vector<std::pair<T1, T2>> t = bucks[i].extractAll();
        elements.insert(elements.end(), t.begin(), t.end());
    }
    return elements;
}

template<typename T1, typename T2>
void Map<T1, T2>::reHeshing()
{
    std::vector<std::pair<T1, T2>> elements = bucks[0].extractAll();
    for(int i = 1; i < count_buckeds; i++){
        std::vector<std::pair<T1, T2>> t = bucks[i].extractAll();
        elements.insert(elements.end(), t.begin(), t.end());
    }
    count_buckeds *= 2;
    bucks.clear();
    bucks.resize(count_buckeds);
    for(size_t i = 0; i < elements.size(); i++){
        long long hash = hashing(elements[i].first);
        bucks[hash % count_buckeds].insert(elements[i].first, elements[i].second);
    }
}

long long hashing(int key){
    return key;
}

long long hashing(std::string key){
    long long t = 0;
    for(char& ch: key){
        t = t * 31 + static_cast<long long>(ch);
    }
    return t;
}