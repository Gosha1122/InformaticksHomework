#include <iostream>
#include "priorityqueue.h"

using namespace std;

int main() {
    PriorityQueue pq;
    pq.push(10, 1);
    pq.push(11, 2);
    pq.push(3, 4);
    pq.push(5, 0);
    pq.push(-1, 10);
    cout << pq.pop() << " " << pq.pop() << " " << pq.pop() << " " << pq.pop() << " " << pq.pop() << " " << pq.pop() << endl;
}