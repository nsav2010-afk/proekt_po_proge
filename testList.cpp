#include "doctest.h"
#include "List.h"

using namespace std;
TEST_CASE("push and pop") {
    DoublyLinkedList list;


    list.push_back(10);
    list.push_front(20);

    CHECK_EQ(list.size(), 2);
    CHECK(list.empty() == false);

    CHECK_EQ(list.pop_front(), 20);
    CHECK_EQ(list.pop_back(), 10);
    CHECK(list.empty() == true);
}

TEST_CASE("exceptions on empty") {
    DoublyLinkedList list;
    CHECK_THROWS_AS(list.pop_front(), out_of_range);
    CHECK_THROWS_AS(list.pop_back(), out_of_range);
}