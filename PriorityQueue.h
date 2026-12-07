#pragma once
#include <stdexcept>
//используем свою кучу т.к. и вставка и удаление работают за o(log(n)), поиск максимума за o(1)
using namespace std;

class PriorityQueue {
private:
    int* data;
    int capacity;
    int count;

    void resize();
    void siftUp(int i);
    void siftDown(int i);

public:
    PriorityQueue();
    PriorityQueue(PriorityQueue& other);
    ~PriorityQueue();

    int top() const;
    void push(int value);
    void pop();
    void removeMax();
    void merge(PriorityQueue& other);

    bool empty() const;
    int size() const;
};
