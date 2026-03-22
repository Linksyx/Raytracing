#include "rtweekend.h"

#include "camera.h"
#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"

int main() {
    hittable_list world;

    auto material_ground = make_shared<lambertian>(color(0.5, 0.5, 0.5));

    // Nested colored glass sphere
    auto mat_glass = make_shared<dielectric>(1.50);
    auto mat_air = make_shared<dielectric>(1.00 / 1.50);

    auto mat_core_red = make_shared<lambertian>(color(0.8, 0.1, 0.1));
    auto mat_side_blue = make_shared<lambertian>(color(0.1, 0.2, 0.8));
    auto mat_side_gold = make_shared<metal>(color(0.8, 0.6, 0.2), 0.1);

    world.add(make_shared<sphere>(point3(0.0, -100.5, -1.0), 100.0, material_ground));

    // The Matryoshka Center Point
    point3 center(0.0, 0.0, -1.0);

    // Shell 1 (Outer)
    world.add(make_shared<sphere>(center, 1.00, mat_glass)); 
    world.add(make_shared<sphere>(center, 0.95, mat_air));   

    // Shell 2
    world.add(make_shared<sphere>(center, 0.80, mat_glass));
    world.add(make_shared<sphere>(center, 0.75, mat_air));

    // Shell 3
    world.add(make_shared<sphere>(center, 0.60, mat_glass));
    world.add(make_shared<sphere>(center, 0.55, mat_air));

    // Shell 4
    world.add(make_shared<sphere>(center, 0.40, mat_glass));
    world.add(make_shared<sphere>(center, 0.35, mat_air));

    // core
    world.add(make_shared<sphere>(center, 0.20, mat_core_red)); // Solid red center

    // other spheres to see interaction
    world.add(make_shared<sphere>(point3(-1.6, -0.2, -1.0), 0.3, mat_side_blue));
    world.add(make_shared<sphere>(point3(1.6, -0.2, -1.0), 0.3, mat_side_gold));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 400;

    cam.samples_per_pixel = 100;
    cam.max_depth = 50; // fast enough but may not be enough

    cam.vfov = 40;
    cam.lookfrom = point3(-3, 1, 2);
    cam.lookat = point3(0, 0, -1);
    cam.vup = vec3(0, 1, 0);

    cam.render(world);
}