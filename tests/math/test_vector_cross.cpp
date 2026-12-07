#include <catch2/catch_test_macros.hpp>
#include "math/Vector.h"
#include "test_helpers.h"

TEST_CASE("Vector cross product", "[math][vector][cross]") {
    SECTION("Standard basis vectors follow right-hand rule") {
        Vector i(1.0, 0.0, 0.0);
        Vector j(0.0, 1.0, 0.0);
        Vector k(0.0, 0.0, 1.0);

        requireVectorsEqual(i.cross(j), k);
        requireVectorsEqual(j.cross(k), i);
        requireVectorsEqual(k.cross(i), j);
    }

    SECTION("Cross product is anti-commutative") {
        Vector a(1.0, 2.0, 3.0);
        Vector b(4.0, 5.0, 6.0);

        requireVectorsEqual(a.cross(b), -1.0 * b.cross(a));
    }

    SECTION("Computes cross product of arbitrary vectors") {
        Vector a(1.0, 2.0, 3.0);
        Vector b(4.0, 5.0, 6.0);

        // (2*6 - 3*5, 3*4 - 1*6, 1*5 - 2*4) = (-3, 6, -3)
        requireVectorsEqual(a.cross(b), Vector(-3.0, 6.0, -3.0));
    }

    SECTION("Result is orthogonal to both input vectors") {
        Vector a(2.0, -3.0, 1.0);
        Vector b(5.0, 1.0, -2.0);
        Vector c = a.cross(b);

        REQUIRE(c.dot(a) == 0.0);
        REQUIRE(c.dot(b) == 0.0);
    }

    SECTION("Cross product of parallel vectors is zero vector") {
        Vector a(2.0, 4.0, 6.0);
        Vector b(1.0, 2.0, 3.0);

        requireVectorsEqual(a.cross(b), Vector(0.0, 0.0, 0.0));
        requireVectorsEqual(a.cross(a), Vector(0.0, 0.0, 0.0));
    }
}
