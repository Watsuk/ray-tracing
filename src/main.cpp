#include <iostream>
#include <memory>
#include "raytracer/app.hpp"
#include "math/Vector.h"
#include "geometry/Ray.h"
#include "geometry/Sphere.h"
#include "geometry/plane.h"
#include "geometry/Triangle.h"
#include "render/Camera.h"
#include "colour/Colour.h"
#include "render/trace.h"
#include "render/Image.h"
#include "io/JpegSaver.h"
#include "scene/scene.h"
#include "material/Material.h"

int main() {
    std::cout << raytracer::get_greeting() << "\n";

    Camera camera(Vector(0, 0, -1), 5.0);

    Scene scene(Vector(-1, 1, -1));
    scene.add(std::make_unique<Sphere>(Vector(0, 0, 9), 5, Material(Colour(0, 1, 0))));
    scene.add(std::make_unique<Plane>(Vector(0, -5, 0), Vector(0, 1, 0), Material(Colour(0.8, 0.8, 0.8))));
    scene.add(std::make_unique<Triangle>(
        Vector(4.5, -5.0, 8.0),
        Vector(7.0, 2.5, 7.5),
        Vector(11.5, -5.0, 5.5),
        Material(Colour(0.9, 0.2, 0.2))));

    const unsigned int width = 800;
    const unsigned int height = 800;

    Image image = camera.render(scene, width, height);

    JpegSaver saver("image.jpg");
    saver.save(image);

    std::cout << "Rendered and saved " << width << "x" << height << " image to image.jpg\n";

    return 0;
}
