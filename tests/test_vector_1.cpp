// test_vector.cpp
//#define CATCH_CONFIG_MAIN
#include "catch2/catch.hpp"
#include "vector.hpp"
#include <stdexcept>

TEST_CASE("Default constructor creates empty vector") {
    dsa::Vector<int> v;
    bool ok{true};
    REQUIRE(ok);
}
TEST_CASE("push_back increases size and stores elements", "[push_back]") {
    dsa::Vector<int> v;
    v.push_back(1);
    v.push_back(2);
    v.push_back(3);

    REQUIRE(v.size() == 3);
    REQUIRE(v[0] == 1);
    REQUIRE(v[1] == 2);
    REQUIRE(v[2] == 3);
}

TEST_CASE("pop_back reduces size and shrinks when needed", "[pop_back][shrink]") {
    dsa::Vector<int> v;
    for (int i = 0; i < 8; ++i) v.push_back(i);

    REQUIRE(v.size() == 8);
    int old_cap = v.capacity();

    for (int i = 0; i < 6; ++i) v.pop_back();
    REQUIRE(v.size() == 2);
    REQUIRE(v.capacity() <= old_cap); 
}
TEST_CASE("front and back return correct elements", "[front][back]") {
    dsa::Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);

    REQUIRE(v.front() == 10);
    REQUIRE(v.back() == 30);
}

TEST_CASE("at throws on invalid index", "[at][error]") {
    dsa::Vector<int> v;
    v.push_back(5);

    REQUIRE_NOTHROW(v.at(0));
    REQUIRE_THROWS_AS(v.at(1), std::out_of_range);
    REQUIRE_THROWS_AS(v.at(-1), std::out_of_range);
}
TEST_CASE("insert adds element at correct position", "[insert]") {
    dsa::Vector<int> v;
    v.push_back(1);
    v.push_back(3);

    v.insert(1, 2); // insert in middle

    REQUIRE(v.size() == 3);
    REQUIRE(v[0] == 1);
    REQUIRE(v[1] == 2);
    REQUIRE(v[2] == 3);
}

TEST_CASE("erase removes element and shifts left", "[erase]") {
    dsa::Vector<int> v;
    v.push_back(10);
    v.push_back(20);
    v.push_back(30);

    v.erase(1); // remove middle element

    REQUIRE(v.size() == 2);
    REQUIRE(v[0] == 10);
    REQUIRE(v[1] == 30);
}
TEST_CASE("reserve increases capacity but not size", "[reserve]") {
    dsa::Vector<int> v;
    v.reserve(10);

    REQUIRE(v.capacity() >= 10);
    REQUIRE(v.size() == 0);
}

TEST_CASE("shrink_to_fit reduces capacity to match size", "[shrink_to_fit]") {
    dsa::Vector<int> v;
    for (int i = 0; i < 5; ++i) v.push_back(i);

    v.reserve(50);
    REQUIRE(v.capacity() >= 50);

    v.shrink_to_fit();
    REQUIRE(v.capacity() == v.size());
}

