#include "doctest.h"
#include "Heap.h"

using namespace std;
TEST_CASE("mx element on top") {
    Heap h;
    h.push(10);
    h.push(50);
    h.push(30);

    CHECK_EQ(h.getSize(), 3);
    CHECK_EQ(h.top(), 50);
}

TEST_CASE("pop elements") {
    Heap h;
    h.push(5);
    h.push(1);
    h.push(9);
    h.push(3);

    CHECK_EQ(h.pop(), 9);
    CHECK_EQ(h.pop(), 5);
    CHECK_EQ(h.pop(), 3);
    CHECK_EQ(h.pop(), 1);
    CHECK(h.empty() == true);
}

TEST_CASE("exception on empty") {
    Heap h;
    CHECK_THROWS_AS(h.top(), out_of_range);
    CHECK_THROWS_AS(h.pop(), out_of_range);
}