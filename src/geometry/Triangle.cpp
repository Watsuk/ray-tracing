#include "geometry/Triangle.h"
#include <cmath>

namespace {
Vector computeUnitNormal(const Vector& a, const Vector& b, const Vector& c) {
    Vector cross = (b - a).cross(c - a);
    double length = cross.length();
    if (length == 0.0) {
        return Vector(0.0, 0.0, 0.0);
    }
    return cross * (1.0 / length);
}
} // namespace

Triangle::Triangle(const Vector& a, const Vector& b, const Vector& c, const Material& material)
    : _a(a), _b(b), _c(c), _normal(computeUnitNormal(a, b, c)), _material(material.clone()) {}

std::optional<Hit> Triangle::hit(const Ray& ray) const {
    constexpr double epsilon = 1e-12;

    Vector edge1 = _b - _a;
    Vector edge2 = _c - _a;
    Vector pvec = ray.direction().cross(edge2);
    double det = edge1.dot(pvec);

    if (std::abs(det) < epsilon) {
        return std::nullopt;
    }

    double invDet = 1.0 / det;
    Vector tvec = ray.origin() - _a;
    double u = tvec.dot(pvec) * invDet;
    if (u < 0.0 || u > 1.0) {
        return std::nullopt;
    }

    Vector qvec = tvec.cross(edge1);
    double v = ray.direction().dot(qvec) * invDet;
    if (v < 0.0 || u + v > 1.0) {
        return std::nullopt;
    }

    double t = edge2.dot(qvec) * invDet;
    if (t <= 0.0) {
        return std::nullopt;
    }

    return Hit{t, ray.at(t), _normal, _material};
}
