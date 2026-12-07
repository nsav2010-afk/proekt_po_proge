#include "MapNew.h"

// полиномиальный хэш
int Map::getHash(string& key) const {
    long long hashVal = 0;
    for (char c : key) {
        hashVal = (hashVal * 31 + c) % numBuckets;
    }
    return (int)hashVal;
}

void Map::rehash() {
    int newNumBuckets = numBuckets * 2;
    Node** newBuckets = new Node*[newNumBuckets]();

    for (int i = 0; i < numBuckets; ++i) {
        Node* curr = buckets[i];
        while (curr) {
            Node* next = curr->next;

            long long hashVal = 0;
            for (char c : curr->key) {
                hashVal = (hashVal * 31 + c) % newNumBuckets;
            }
            int newIndex = (int)hashVal;

            curr->next = newBuckets[newIndex];
            newBuckets[newIndex] = curr;
            curr = next;
        }
    }
    delete[] buckets;
    buckets = newBuckets;
    numBuckets = newNumBuckets;
}

Map::Map(int initialCapacity) : numBuckets(initialCapacity), count(0) {
    buckets = new Node*[numBuckets]();
}

Map::~Map() {
    clear();
    delete[] buckets;
}

void Map::insert(string& key, int value) {
    if (count >= numBuckets) rehash();

    int index = getHash(key);
    Node* curr = buckets[index];

    while (curr) {
        if (curr->key == key) {
            curr->value = value;
            return;
        }
        curr = curr->next;
    }

    Node* newNode = new Node(key, value);
    newNode->next = buckets[index];
    buckets[index] = newNode;
    count++;
}

int& Map::operator[](string& key) {
    int index = getHash(key);
    Node* curr = buckets[index];

    while (curr) {
        if (curr->key == key) return curr->value;
        curr = curr->next;
    }

    insert(key, 0);

    index = getHash(key);
    curr = buckets[index];
    while (curr) {
        if (curr->key == key) return curr->value;
        curr = curr->next;
    }

}

int Map::at(string& key) const {
    int index = getHash(key);
    Node* curr = buckets[index];
    while (curr) {
        if (curr->key == key) return curr->value;
        curr = curr->next;
    }
    throw out_of_range("not found");
}

void Map::erase(string& key) {
    int index = getHash(key);
    Node* curr = buckets[index];
    Node* prev = nullptr;

    while (curr) {
        if (curr->key == key) {
            if (prev) prev->next = curr->next;
            else buckets[index] = curr->next;
            delete curr;
            count--;
            return;
        }
        prev = curr;
        curr = curr->next;
    }
    throw out_of_range("not found");
}

bool Map::contains(string& key) const {
    int index = getHash(key);
    Node* curr = buckets[index];
    while (curr) {
        if (curr->key == key) return true;
        curr = curr->next;
    }
    return false;
}

void Map::clear() {
    for (int i = 0; i < numBuckets; ++i) {
        Node* curr = buckets[i];
        while (curr) {
            Node* next = curr->next;
            delete curr;
            curr = next;
        }
        buckets[i] = nullptr;
    }
    count = 0;
}

int Map::size() const {
    return count;
}

void Map::printAll() const {
    for (int i = 0; i < numBuckets; ++i) {
        Node* curr = buckets[i];
        while (curr) {
            cout << curr->key << ":" << curr->value << endl;
            curr = curr->next;
        }
    }
}