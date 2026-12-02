#include "priorityqueue.h"


PriorityQueue::~PriorityQueue(){

}

PriorityQueue::PriorityQueue()
{
    mass.push_back({-1, -1});
    size = 0;
}

void PriorityQueue::push(std::pair<int, int> value){
    mass.push_back(value);
    size++;
    int i = size;
    while(i != 1 && mass[i / 2].first < mass[i].first){
        swap(mass[i / 2], mass[i]);
        i /= 2;
    }
}

void PriorityQueue::push(int priority, int value)
{
    this->push({priority, value});
}

int PriorityQueue::find_max_priority()
{
    if(size == 0){
        throw std::invalid_argument("Очередь пуста");
        return -1;
    }

    return mass[1].second;

}

int PriorityQueue::pop() {
    if(size == 0){
        throw std::invalid_argument("Очередь пуста");
        return -1;
    }

    std::pair<int, int> value = mass[1];
    mass[1] = mass[size];
    mass.pop_back();
    size--;
    int i = 1;
    while((2 * i <= size && mass[i] < mass[i * 2]) || (2 * i + 1 <= size && mass[i] < mass[i * 2 + 1])){
        if(2 * i + 1 <= size && mass[2 * i] < mass[2 * i + 1]){
            swap(mass[i], mass[2 * i + 1]);
            i = 2 * i + 1;
        }else{
            swap(mass[i], mass[2 * i]);
            i = 2 * i;
        }
    }
    return value.second;
}


int PriorityQueue::count(){
    return size;
}

void PriorityQueue::delete_max_priority()
{
    if(size == 0){
        throw std::invalid_argument("Очередь пуста");
        return;
    }

    mass[1] = mass[size];
    mass.pop_back();
    size--;
    int i = 1;
    while((2 * i <= size && mass[i] < mass[i * 2]) || (2 * i + 1 <= size && mass[i] < mass[i * 2 + 1])){
        if(2 * i + 1 <= size && mass[2 * i] < mass[2 * i + 1]){
            swap(mass[i], mass[2 * i + 1]);
            i = 2 * i + 1;
        }else{
            swap(mass[i], mass[2 * i]);
            i = 2 * i;
        }
    }
}

