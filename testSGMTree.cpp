#include "doctest.h"
#include "SegmentTree.h"
#include <vector>

using namespace std;
TEST_CASE("build and query") {
    vector<int> arr = {1, 3, 5, 7, 9, 11};
    SegmentTree st(arr);

    CHECK_EQ(st.query(0, 5), 36);
    CHECK_EQ(st.query(1, 3), 15);
    CHECK_EQ(st.query(2, 2), 5);
}

TEST_CASE("update and query") {
    vector<int> arr = {1, 2, 3, 4, 5};
    SegmentTree st(arr);

    st.update(2, 10);
    CHECK_EQ(st.query(1, 3), 16);
    CHECK_EQ(st.query(0, 4), 22);
}

TEST_CASE("exception") {
    vector<int> arr = {1, 2, 3};
    SegmentTree st(arr);

    CHECK_THROWS_AS(st.query(-1, 2), out_of_range);
    CHECK_THROWS_AS(st.update(5, 10), out_of_range);
}