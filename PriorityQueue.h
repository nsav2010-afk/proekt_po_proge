#pragma once
#include <stdexcept>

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