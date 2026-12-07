#pragma once

#include <memory>
#include <optional>
#include "math/Vector.h"
#include "geometry/Ray.h"
#include "geometry/shape.h"
#include "geometry/Hit.h"
#include "material/Material.h"

class Triangle : public Shape {
private:
    Vector _a;
    Vector _b;
    Vector _c;
    Vector _normal;
    std::shared_ptr<Material> _material;

public:
    Triangle(const Vector& a, const Vector& b, const Vector& c, const Material& material);

    std::optional<Hit> hit(const Ray& ray) const override;
};
