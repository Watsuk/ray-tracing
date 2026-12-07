#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include "geometry/Triangle.h"
#include "geometry/Ray.h"
#include "geometry/shape.h"
#include "material/FlatShader.h"
#include "material/Material.h"
#include "colour/Colour.h"
#include "light/Light.h"
#include "test_helpers.h"

using Catch::Matchers::WithinAbs;

TEST_CASE("Triangle ray intersection", "[geometry][triangle]") {
    FlatShader red(Colour(1.0, 0.0, 0.0));
    Triangle tri(Vector(0.0, 0.0, 5.0), Vector(2.0, 0.0, 5.0), Vector(0.0, 2.0, 5.0), red);

    SECTION("Hits triangle: returns t, point, unit normal and material") {
        Ray ray(Vector(0.5, 0.5, -1.0), Vector(0.0, 0.0, 1.0));

        auto hit = tri.hit(ray);
        REQUIRE(hit.has_value());
        REQUIRE_THAT(hit->t, WithinAbs(6.0, tolerance));
        requireVectorsEqual(hit->point, Vector(0.5, 0.5, 5.0));
        requireVectorsEqual(hit->normal, Vector(0.0, 0.0, 1.0));
        REQUIRE(hit->material != nullptr);

        Light dummyLight(Vector(0.0, 0.0, -1.0), Colour(1.0, 1.0, 1.0));
        REQUIRE(hit->material->shade(*hit, dummyLight) == Colour(1.0, 0.0, 0.0));
    }

    SECTION("Hits tilted triangle: returns exact t, point and computed normal") {
        Triangle tilted(Vector(0.0, 0.0, 0.0), Vector(4.0, 0.0, 0.0), Vector(0.0, 3.0, 4.0), Material(Colour(0.0, 1.0, 0.0)));
        Ray ray(Vector(1.0, 0.75, -5.0), Vector(0.0, 0.0, 2.0));

        auto hit = tilted.hit(ray);
        REQUIRE(hit.has_value());
        REQUIRE_THAT(hit->t, WithinAbs(3.0, tolerance));
        requireVectorsEqual(hit->point, Vector(1.0, 0.75, 1.0));
        requireVectorsEqual(hit->normal, Vector(0.0, -0.8, 0.6));
    }

    SECTION("Ray misses triangle outside each edge and when parallel") {
        // Outside edge AC (u < 0)
        REQUIRE_FALSE(tri.hit(Ray(Vector(-0.5, 0.5, -1.0), Vector(0.0, 0.0, 1.0))).has_value());
        // Outside edge AB (v < 0)
        REQUIRE_FALSE(tri.hit(Ray(Vector(0.5, -0.5, -1.0), Vector(0.0, 0.0, 1.0))).has_value());
        // Outside edge BC (u + v > 1)
        REQUIRE_FALSE(tri.hit(Ray(Vector(1.5, 1.5, -1.0), Vector(0.0, 0.0, 1.0))).has_value());
        // Parallel to triangle plane
        REQUIRE_FALSE(tri.hit(Ray(Vector(0.5, 0.5, -1.0), Vector(1.0, 0.0, 0.0))).has_value());
    }

    SECTION("Triangle behind the ray returns nothing") {
        Triangle behind(Vector(0.0, 0.0, -5.0), Vector(2.0, 0.0, -5.0), Vector(0.0, 2.0, -5.0), red);
        Ray ray(Vector(0.5, 0.5, -1.0), Vector(0.0, 0.0, 1.0));

        REQUIRE_FALSE(behind.hit(ray).has_value());
    }

    SECTION("Polymorphism: Shape reference calls Triangle::hit") {
        const Shape& shape = tri;
        Ray ray(Vector(0.5, 0.5, -1.0), Vector(0.0, 0.0, 1.0));

        auto hit = shape.hit(ray);
        REQUIRE(hit.has_value());
        REQUIRE_THAT(hit->t, WithinAbs(6.0, tolerance));
        requireVectorsEqual(hit->point, Vector(0.5, 0.5, 5.0));
        requireVectorsEqual(hit->normal, Vector(0.0, 0.0, 1.0));
    }
}
