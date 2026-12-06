#include "qt/AxisAlignedBoundingBox.h"
#include "catch2/catch.hpp"

TEST_CASE("collides", "[aabb]") {
    SECTION("overlapping boxes") {
        AxisAlignedBoundingBox a(0, 0, 2, 2), b(1, 1, 3, 3);
        REQUIRE(collides(a, b));
    }
    SECTION("disjoint boxes") {
        AxisAlignedBoundingBox a(0, 0, 1, 1), b(5, 5, 6, 6);
        REQUIRE_FALSE(collides(a, b));
    }
    SECTION("touching edge counts as collision") {
        AxisAlignedBoundingBox a(0, 0, 1, 1), b(1, 0, 2, 1);
        REQUIRE(collides(a, b));
    }
    SECTION("one box inside the other") {
        AxisAlignedBoundingBox a(0, 0, 10, 10), b(2, 2, 3, 3);
        REQUIRE(collides(a, b));
        REQUIRE(collides(b, a));
    }
}

TEST_CASE("contains", "[aabb]") {
    AxisAlignedBoundingBox a(0, 0, 10, 10);
    SECTION("inner box is contained") {
        REQUIRE(a.contains(AxisAlignedBoundingBox(2, 2, 3, 3)));
    }
    SECTION("outer box is not contained") {
        REQUIRE_FALSE(AxisAlignedBoundingBox(2, 2, 3, 3).contains(a));
    }
    SECTION("box sticking out is not contained") {
        REQUIRE_FALSE(a.contains(AxisAlignedBoundingBox(5, 5, 11, 11)));
    }
}

TEST_CASE("operator==", "[aabb]") {
    SECTION("same boxes") {
        REQUIRE(AxisAlignedBoundingBox(0, 0, 1, 1) == AxisAlignedBoundingBox(0, 0, 1, 1));
    }
    SECTION("different boxes") {
        REQUIRE_FALSE(AxisAlignedBoundingBox(0, 0, 1, 1) == AxisAlignedBoundingBox(0, 0, 1, 2));
    }
}