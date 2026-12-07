#include "doctest.h"
#include "BST.h"
using namespace std;

TEST_CASE("insert and search") {
    BST tree;
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);

    CHECK(tree.contains(50) == true);
    CHECK(tree.contains(30) == true);
    CHECK(tree.contains(70) == true);
    CHECK(tree.contains(100) == false);
}

TEST_CASE("remove nodes") {
    BST tree;
    tree.insert(50);
    tree.insert(30);
    tree.insert(70);
    tree.insert(20);
    tree.insert(40);

    tree.remove(20);
    CHECK(tree.contains(20) == false);

    tree.remove(30);
    CHECK(tree.contains(30) == false);
    CHECK(tree.contains(40) == true);

    tree.remove(50);
    CHECK(tree.contains(50) == false);
}