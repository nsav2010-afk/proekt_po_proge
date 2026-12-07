#pragma once
#include <stdexcept>
#include <string>
#include <iostream>

using namespace std;

class Map {
private:
    struct Node {
        string key;
        int value;
        Node* next;
        Node(string& k, int v) : key(k), value(v), next(nullptr) {}
    };

    Node** buckets;
    int numBuckets;
    int count;

    int getHash(string& key) const;
    void rehash();

public:
    Map(int initialCapacity = 533);
    ~Map();

    void insert(string& key, int value);
    int& operator[](string& key);
    int at(string& key) const;
    void erase(string& key);
    bool contains(string& key) const;
    void clear();
    int size() const;
    void printAll() const;
};