#include "raytracingutil.h"

#include "bvh.h"
#include "camera.h"
#include "environment.h"
#include "hittable_list.h"
#include "material.h"
#include "mesh.h"
#include "sphere.h"
#include "texture.h"
#include "triangle.h"


int main() {
    hittable_list world;

    // Desert ground
    auto sand = make_shared<lambertian>(color(0.84, 0.72, 0.5));
    world.add(make_shared<sphere>(point3(0,-1000,0), 1000, sand));

    // Pyramids receding into the distance: a gold-capped great pyramid and two smaller ones
    auto stone = make_shared<lambertian>(color(0.8, 0.65, 0.4));
    auto stone2 = make_shared<lambertian>(color(0.72, 0.58, 0.36));
    auto gold = make_shared<metal>(color(0.9, 0.7, 0.25), 0.15);
    auto pyramid = [&](point3 c, double half, double height, shared_ptr<material> m) {
        point3 a(c.x()-half, 0, c.z()-half), b(c.x()+half, 0, c.z()-half);
        point3 d(c.x()+half, 0, c.z()+half), e(c.x()-half, 0, c.z()+half);
        point3 apex(c.x(), height, c.z());
        world.add(make_shared<triangle>(a, b, apex, m));
        world.add(make_shared<triangle>(b, d, apex, m));
        world.add(make_shared<triangle>(d, e, apex, m));
        world.add(make_shared<triangle>(e, a, apex, m));
    };
    pyramid(point3(0,0,-14), 5.0, 5.5, stone);
    pyramid(point3(-9,0,-10), 3.0, 3.2, stone2);
    pyramid(point3(8.5,0,-9), 2.4, 2.6, stone2);
    pyramid(point3(-3.2,0,-1), 0.9, 1.1, gold);   // small golden one up front

    // Foreground: mirror ball, glass ball (hollow), and a copper ball on the sand
    world.add(make_shared<sphere>(point3(-2.2,1,2), 1, make_shared<metal>(color(0.9, 0.92, 0.95), 0.0)));
    world.add(make_shared<sphere>(point3(0.8,1,3.2), 1, make_shared<dielectric>(1.5)));
    world.add(make_shared<sphere>(point3(0.8,1,3.2), 0.9, make_shared<dielectric>(1.0/1.5)));
    world.add(make_shared<sphere>(point3(3.2,0.7,1), 0.7, make_shared<metal>(color(0.8, 0.45, 0.3), 0.2)));

    // A few stacked-stone cairns
    auto pebble = make_shared<lambertian>(color(0.45, 0.43, 0.42));
    for (double x : {-5.5, 5.8}) {
        world.add(make_shared<sphere>(point3(x,0.5,-2), 0.5, pebble));
        world.add(make_shared<sphere>(point3(x,1.3,-2), 0.35, pebble));
        world.add(make_shared<sphere>(point3(x,1.8,-2), 0.22, pebble));
    }

    // Wrap everything in a BVH
    world = hittable_list(make_shared<bvh_node>(world));


    camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
    cam.image_width  = 600;
    cam.samples_per_pixel = 200;
    cam.max_depth    = 50;

    cam.vfov     = 38;
    cam.lookfrom = point3(0, 2.2, 10);
    cam.lookat   = point3(0, 1.8, 0);
    cam.vup      = vec3(0, 1, 0);

    cam.defocus_angle = 0.3;
    cam.focus_dist    = 10;

    cam.env = make_shared<procedural_sky>(vec3(-0.6, 0.55, 0.5), 8.0);

    cam.render(world);
}
