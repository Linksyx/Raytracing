#include "rtweekend.h"

#include "camera.h"
#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"

int main() {
    hittable_list world;

    // création d'une pièce presque fermée métalliques pour voir l'effet des mirroirs (quelques teintes)
    auto mirror_floor = make_shared<metal>(color(0.8, 0.8, 0.9));
    auto mirror_ceiling = make_shared<metal>(color(0.9, 0.9, 0.9));
    auto mirror_wall_x = make_shared<metal>(color(0.9, 0.8, 0.8));
    auto mirror_wall_z = make_shared<metal>(color(0.8, 0.9, 0.8));

    double R = 1000.0; // Rayon géant pour simuler des plans

    

    // murs axe x
    world.add(make_shared<sphere>(point3(-R - 1.5, 0.0, 0.0), R, mirror_wall_x)); 
    world.add(make_shared<sphere>(point3(R + 1.5, 0.0, 0.0), R, mirror_wall_x));  

    // murs axe y
    world.add(make_shared<sphere>(point3(0.0, 0.0, -R - 3.0), R, mirror_wall_z)); 
    world.add(make_shared<sphere>(point3(0.0, 0.0, R + 1.0), R, mirror_wall_z));  

    // objet au centre
    auto material_center = make_shared<lambertian>(color(0.8, 0.2, 0.3));
    world.add(make_shared<sphere>(point3(0.0, 0.0, -1.0), 0.5, material_center));

    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width = 400;
    cam.samples_per_pixel = 100;

    cam.max_depth = 20;

    cam.render(world);
}