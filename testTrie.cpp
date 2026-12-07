#include "doctest.h"
#include "Trie.h"

TEST_CASE("Trie: Insert and Search") {
    Trie trie;
    trie.insert((string &) "apple");
    trie.insert((string &) "app");
    trie.insert((string &) "banana");

    CHECK(trie.search((string &) "apple") == true);
    CHECK(trie.search((string &) "app") == true);
    CHECK(trie.search((string &) "banana") == true);

    CHECK(trie.search((string &) "appl") == false);
    CHECK(trie.search((string &) "orange") == false);
}

TEST_CASE("Trie: Prefix matching") {
    Trie trie;
    trie.insert((string &) "car");
    trie.insert((string &) "cart");
    trie.insert((string &) "cat");

    CHECK(trie.startsWith((string &) "ca") == true);
    CHECK(trie.startsWith((string &) "car") == true);
    CHECK(trie.startsWith((string &) "cat") == true);
    CHECK(trie.startsWith((string &) "dog") == false);
}