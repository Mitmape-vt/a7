// test_vector_iterator.cpp
#define CATCH_CONFIG_MAIN // must be in one
#include "catch2/catch.hpp"
#include <algorithm>  //for std::max
#include "vector.hpp"
#include "matrix.hpp"

TEST_CASE("non-const iterator dereference") {
    dsa::Vector<int> v; bool ok{true};
    for (int i{1}; i<=5; i++) 
        v.push_back(i);
    auto it = v.begin();
    ok = ok && (*it == 1);
    *it = 10;
    ok = ok && (v[0] == 10);
    
    REQUIRE(ok);
}



TEST_CASE("iterator pre-increment works") {
    dsa::Vector<int> v;
    for (int i{0}; i < 5; ++i) v.push_back(i);  // [0,1,2,3,4]

    auto it = v.begin();
    REQUIRE(*it == 0);
    ++it; REQUIRE(*it == 1);
    ++it; REQUIRE(*it == 2);
    ++it; REQUIRE(*it == 3);
    ++it; REQUIRE(*it == 4);
    REQUIRE(it != v.end());
    ++it; // now one past last
    REQUIRE(it == v.end());
}

TEST_CASE("iterator post-increment returns previous value") {
    dsa::Vector<int> v;
    for (int i{0}; i < 5; ++i) v.push_back(i);  // [0,1,2,3,4]

    auto it = v.begin();
    auto old = it++;
    REQUIRE(*old == 0);
    REQUIRE(*it  == 1);

    old = it++;
    REQUIRE(*old == 1);
    REQUIRE(*it  == 2);
}

TEST_CASE("iterator pre/post-decrement from end") {
    dsa::Vector<int> v;
    for (int i{0}; i < 5; ++i) v.push_back(i);  // [0,1,2,3,4]

    auto it = v.end();   // one past last
    --it; REQUIRE(*it == 4);
    auto old = it--;     // post-decrement: old points to 4
    REQUIRE(*old == 4);
    REQUIRE(*it  == 3);
    --it; REQUIRE(*it == 2);
    --it; REQUIRE(*it == 1);
    --it; REQUIRE(*it == 0);
    REQUIRE(it == v.begin());
}

TEST_CASE("iterator insert and erase") {
    dsa::Vector<int> v;
    for (int i{0}; i < 5; ++i) v.push_back(i);  // [0,1,2,3,4]

    // insert 99 before index 2 [0,1,99,2,3,4]
    auto it = v.begin(); ++it; ++it; // points to 2 (former index 2)
    it = v.insert(it, 99);
    REQUIRE(*it == 99);
    REQUIRE(v[0] == 0);
    REQUIRE(v[1] == 1);
    REQUIRE(v[2] == 99);
    REQUIRE(v[3] == 2);

    // erase the inserted 99  back to [0,1,2,3,4]
    it = v.erase(it);
    REQUIRE(*it == 2);
    REQUIRE(v.size() == 5);
    REQUIRE(v[0] == 0);
    REQUIRE(v[1] == 1);
    REQUIRE(v[2] == 2);
    REQUIRE(v[3] == 3);
    REQUIRE(v[4] == 4);
}


TEST_CASE("const_iterator dereference and equality") {
    dsa::Vector<int> v;
    for (int i{0}; i < 5; ++i) v.push_back(i);
    const dsa::Vector<int>& cv = v;

    auto it = cv.begin();
    REQUIRE(*it == 0);
    auto it2 = cv.begin();
    REQUIRE(it == it2);
    auto endIt = cv.end();
    REQUIRE(it != endIt);
}

TEST_CASE("const_iterator pre-increment iteration") {
    dsa::Vector<int> v;
    for (int i{0}; i < 5; ++i) v.push_back(i);
    const dsa::Vector<int>& cv = v;

    int expected = 0;
    for (auto it = cv.begin(); it != cv.end(); ++it, ++expected) {
        REQUIRE(*it == expected);
    }
    REQUIRE(expected == 5);
}

TEST_CASE("const_iterator post-increment") {
    dsa::Vector<int> v;
    for (int i{0}; i < 5; ++i) v.push_back(i);
    const dsa::Vector<int>& cv = v;

    auto it = cv.begin();
    auto old = it++;
    REQUIRE(*old == 0);
    REQUIRE(*it  == 1);
}

TEST_CASE("const_iterator decrement from end to last element") {
    dsa::Vector<int> v;
    for (int i{0}; i < 5; ++i) v.push_back(i);
    const dsa::Vector<int>& cv = v;

    auto it = cv.end();
    --it; // last element
    REQUIRE(*it == 4);
    --it; REQUIRE(*it == 3);
    --it; REQUIRE(*it == 2);
    --it; REQUIRE(*it == 1);
    --it; REQUIRE(*it == 0);
    REQUIRE(it == cv.begin());
}



TEST_CASE("Matrix default-initialized to zeros") {
    dsa::Matrix m(2, 3);
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 3; ++j)
            REQUIRE(m(i, j) == 0);
}

TEST_CASE("Matrix element assignment and access") {
    dsa::Matrix m(1, 3);
    m(0,0) = 7; m(0,1) = 8; m(0,2) = 9;
    REQUIRE(m(0,0) == 7);
    REQUIRE(m(0,1) == 8);
    REQUIRE(m(0,2) == 9);
}

TEST_CASE("Matrix addition produces element-wise sum") {
    dsa::Matrix a(1, 2), b(1, 2);
    a(0,0)=1; a(0,1)=2;
    b(0,0)=3; b(0,1)=4;

    dsa::Matrix c = a + b;
    REQUIRE(c(0,0) == 4);
    REQUIRE(c(0,1) == 6);
}

TEST_CASE("Matrix addition throws on dimension mismatch") {
    dsa::Matrix a(1, 2), b(2, 1);
    REQUIRE_THROWS_AS(a + b, std::out_of_range);
}

TEST_CASE("Matrix constructor throws on negative dimensions") {
    REQUIRE_THROWS_AS(dsa::Matrix(-1, 3), std::out_of_range);
    REQUIRE_THROWS_AS(dsa::Matrix(2, -5), std::out_of_range);
}

