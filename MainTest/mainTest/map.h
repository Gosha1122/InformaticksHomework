#ifndef MAP_H
#define MAP_H

#include "bucked.cpp"

template <typename T>
long long hashing(T key);

template <typename T1, typename T2>
class Map
{
public:
    Map();

    void insert(T1 key, T2 value);
    void erase(T1 key);
    T2 get(T1 key);

private:
    std::vector<Bucked<int>> bucks;
    int count_elements = 0;
    int count_buckeds = 0;

    void reHeshing();
};

#endif // MAP_H
