#include "doctest.h"
#include "MapNew.h"
#include <string>

using namespace std;
TEST_CASE("insert and at") {
    Map m;
    m.insert((string &) "apple", 10);
    m.insert((string &) "banana", 20);
    CHECK_EQ(m.size(), 2);
    CHECK(m.contains((string &) "apple") == true);
    CHECK_EQ(m.at((string &) "apple"), 10);
    CHECK_EQ(m.at((string &) "banana"), 20);
}

TEST_CASE("[] and updates") {
    Map m;
    m.insert((string &) "apple", 10);

    m["apple"] = 15;
    CHECK_EQ(m.at((string &) "apple"), 15);

    m["cherry"]++;
    CHECK_EQ(m.at((string &) "cherry"), 1);
    CHECK_EQ(m.size(), 2);
}

TEST_CASE("erase and clear") {
    Map m;
    m.insert((string &) "a", 1);
    m.insert((string &) "b", 2);

    m.erase((string &) "a");
    CHECK(m.contains((string &) "a") == false);
    CHECK_EQ(m.size(), 1);

    m.clear();
    CHECK_EQ(m.size(), 0);
    CHECK(m.contains((string &) "b") == false);
}

TEST_CASE("exceptions") {
    Map m;
    CHECK_THROWS_AS(m.at("nonexistent"), out_of_range);
    CHECK_THROWS_AS(m.erase("nonexistent"), out_of_range);
}