#ifndef PRIORITYQUEUE_H
#define PRIORITYQUEUE_H

#include <utility>
#include <vector>
#include <stdexcept>

class PriorityQueue{
public:
    ~PriorityQueue();
    PriorityQueue();

    void push(std::pair<int, int> value);
    void push(int priority, int value);
    int find_max_priority();
    int pop();
    int count();
    void delete_max_priority();

private:

    std::vector<std::pair<int, int>> mass;
    int size = 0;


};

#endif // PRIORITYQUEUE_H
