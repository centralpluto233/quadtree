//
// Created by maart on 03/12/2026.
//

#include "qt/Quadtree.h"
#include "catch2/catch.hpp"

#include <cstddef>
#include <stdexcept>

using AABB = AxisAlignedBoundingBox;

TEST_CASE("Quadtree insert", "[quadtree]") {
    Quadtree<int> qt(AABB(0, 0, 100, 100), 2);

    SECTION("normal insert") {
        qt.insert(AABB(1, 1, 2, 2), 1);
        REQUIRE(qt.size() == 1);
    }
    SECTION("insert outside bounds throws") {
        REQUIRE_THROWS_AS(qt.insert(AABB(200, 200, 201, 201), 1), std::out_of_range);
    }
    SECTION("many entries at the same position") {
        for (int i = 0; i < 50; ++i)
            qt.insert(AABB(10, 10, 11, 11), i);
        REQUIRE(qt.size() == 50);
    }
}

TEST_CASE("Quadtree query_region", "[quadtree]") {
    Quadtree<int> qt(AABB(0, 0, 100, 100), 2);

    SECTION("empty tree") {
        REQUIRE(qt.query_region(AABB(0, 0, 100, 100)).empty());
    }
    SECTION("finds only overlapping entries") {
        qt.insert(AABB(1, 1, 2, 2), 1);
        qt.insert(AABB(90, 90, 91, 91), 2);
        qt.insert(AABB(3, 3, 4, 4), 3);
        qt.insert(AABB(5, 5, 6, 6), 4);
        REQUIRE(qt.query_region(AABB(0, 0, 10, 10)).size() == 3);
    }
    SECTION("entry on a split line stays findable") {
        qt.insert(AABB(49, 49, 51, 51), 1);
        qt.insert(AABB(10, 10, 11, 11), 2);
        qt.insert(AABB(80, 80, 81, 81), 3);
        qt.insert(AABB(20, 20, 21, 21), 4);
        REQUIRE(qt.query_region(AABB(50, 50, 50, 50)).size() == 1);
    }
}

TEST_CASE("Quadtree iteration", "[quadtree]") {
    Quadtree<int> qt(AABB(0, 0, 10, 10), 1);

    SECTION("empty tree") {
        REQUIRE(qt.begin() == qt.end());
    }
    SECTION("visits all elements") {
        for (int i = 0; i < 5; ++i)
            qt.insert(AABB(i, i, i + 0.5, i + 0.5), i);
        std::size_t count = 0;
        for (auto it = qt.begin(); it != qt.end(); ++it)
            ++count;
        REQUIRE(count == 5);
    }
}