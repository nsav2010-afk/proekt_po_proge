#include "doctest.h"
#include "Stack.h"

using namespace std;
TEST_CASE("LIFO principe") {
    Stack s;
    s.push(1);
    s.push(2);
    s.push(3);

    CHECK_EQ(s.size(), 3);
    REQUIRE(s.top() == 3);

    s.pop();
    CHECK_EQ(s.top(), 2);
    CHECK_EQ(s.pop(), 2);
    CHECK_EQ(s.size(), 1);
}

TEST_CASE("exception on empty") {
    Stack s;
    CHECK(s.empty() == true);
    CHECK_THROWS_AS(s.top(), out_of_range);
    CHECK_THROWS_AS(s.pop(), out_of_range);
}