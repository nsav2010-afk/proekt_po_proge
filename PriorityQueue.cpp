#include "PriorityQueue.h"

void PriorityQueue::resize() {
    capacity *= 2;
    int* newData = new int[capacity];
    for (int i = 0; i < count; ++i) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
}

void PriorityQueue::siftUp(int i) {
    while (i > 0 && data[(i - 1) / 2] < data[i]) {
        swap(data[i], data[(i - 1) / 2]);

        i = (i - 1) / 2;
    }
}

void PriorityQueue::siftDown(int i) {
    int largest = i;
    int l = 2 * i + 1;
    int r = 2 * i + 2;

    if (l < count && data[l] > data[largest]) largest = l;
    if (r < count && data[r] > data[largest]) largest = r;

    if (largest != i) {
        int temp = data[i];
        data[i] = data[largest];
        data[largest] = temp;
        siftDown(largest);
    }
}

PriorityQueue::PriorityQueue() : capacity(533), count(0) {
    data = new int[capacity];
}

PriorityQueue::PriorityQueue(PriorityQueue& other) : capacity(other.capacity), count(other.count) {
    data = new int[capacity];
    for (int i = 0; i < count; ++i) {
        data[i] = other.data[i];
    }
}

PriorityQueue::~PriorityQueue() {
    delete[] data;
}

int PriorityQueue::top() const {
    if (empty()) throw out_of_range("empty");
    return data[0];
}

void PriorityQueue::push(int value) {
    if (count == capacity) resize();
    data[count++] = value;
    siftUp(count - 1);
}

void PriorityQueue::pop() {
    if (empty()) throw out_of_range("empty");
    data[0] = data[--count];
    siftDown(0);
}

void PriorityQueue::removeMax() {
    pop();
}

void PriorityQueue::merge(PriorityQueue& other) {
    for (int i = 0; i < other.count; ++i) {
        push(other.data[i]);
    }
}

bool PriorityQueue::empty() const { return count == 0; }
int PriorityQueue::size() const { return count; }