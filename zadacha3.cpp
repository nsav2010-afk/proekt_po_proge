#include <iostream>
#include <string>
#include "MapNew.h"

using namespace std;

int main() {
    string line;
    getline(cin, line);
    Map freq;
    string word = "";

    for (int i = 0; i < line.length(); ++i) {
        char c = line[i];
        if (c == ' ' || c == '\t' || c == '\n') {
            if (!word.empty()) {
                if (freq.contains(word)) {
                    freq[word]++;
                } else {
                    freq.insert(word, 1);
                }
                word = "";
            }
        } else word += c;

    }
    if (!word.empty()) {
        if (freq.contains(word)) {
            freq[word]++;
        } else {
            freq.insert(word, 1);
        }
    }
    freq.printAll();
}