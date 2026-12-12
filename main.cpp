#include "raytracingutil.h"

#include "bvh.h"
#include "camera.h"
#include "constant_medium.h"
#include "environment.h"
#include "hittable_list.h"
#include "instance.h"
#include "material.h"
#include "mesh.h"
#include "quad.h"
#include "sphere.h"
#include "texture.h"
#include "triangle.h"

#include <cmath>
#include <string>

static const double room_w = 800;
static const double room_h = 450;
static const double room_d = 900;

static shared_ptr<hittable> placed(shared_ptr<hittable> object, double angle, const vec3& position) {
    return make_shared<translate>(make_shared<rotate_y>(object, angle), position);
}

static shared_ptr<hittable> pedestal(double x, double z, double w, double h, double angle,
                                     shared_ptr<material> mat) {
    auto block = box(point3(-w / 2, 0, -w / 2), point3(w / 2, h, w / 2), mat);
    return placed(block, angle, vec3(x, 0, z));
}

static void add_room(hittable_list& world, hittable_list& lights) {
    auto floor_tiles = make_shared<checker_texture>(80, color(0.05, 0.05, 0.06), color(0.85, 0.83, 0.78));
    auto polished_floor = make_shared<microfacet>(floor_tiles, 0.12, 0.0);
    auto side_wall = make_shared<lambertian>(color(0.72, 0.66, 0.56));
    auto back_wall = make_shared<lambertian>(color(0.42, 0.07, 0.08));
    auto ceiling = make_shared<lambertian>(color(0.8, 0.8, 0.8));

    world.add(make_shared<quad>(point3(0, 0, 0), vec3(room_w, 0, 0), vec3(0, 0, room_d), polished_floor));
    world.add(make_shared<quad>(point3(0, room_h, 0), vec3(room_w, 0, 0), vec3(0, 0, room_d), ceiling));
    world.add(make_shared<quad>(point3(0, 0, 0), vec3(0, room_h, 0), vec3(0, 0, room_d), side_wall));
    world.add(make_shared<quad>(point3(room_w, 0, 0), vec3(0, room_h, 0), vec3(0, 0, room_d), side_wall));
    world.add(make_shared<quad>(point3(0, 0, room_d), vec3(room_w, 0, 0), vec3(0, room_h, 0), back_wall));
    world.add(make_shared<quad>(point3(0, 0, 0), vec3(room_w, 0, 0), vec3(0, room_h, 0), side_wall));

    auto panel_light = make_shared<diffuse_light>(color(9, 8.6, 8));
    for (double z : {230.0, 480.0, 730.0}) {
        point3 corner(220, room_h - 0.5, z);
        vec3 u(360, 0, 0), v(0, 0, 60);
        world.add(make_shared<quad>(corner, u, v, panel_light));
        lights.add(make_shared<quad>(corner, u, v, shared_ptr<material>()));
    }
}

static void add_world_map(hittable_list& world) {
    double cx = 400, bottom = 190, w = 300, h = 150, z = room_d - 1;
    auto map = make_shared<lambertian>(make_shared<image_texture>("assets/earthmap.jpg"));

    point3 p00(cx + w / 2, bottom, z), p10(cx - w / 2, bottom, z);
    point3 p01(cx + w / 2, bottom + h, z), p11(cx - w / 2, bottom + h, z);
    auto lower = make_shared<triangle>(p00, p10, p01, map);
    lower->set_uvs(0, 0, 1, 0, 0, 1);
    auto upper = make_shared<triangle>(p10, p11, p01, map);
    upper->set_uvs(1, 0, 1, 1, 0, 1);
    world.add(lower);
    world.add(upper);

    auto frame = make_shared<microfacet>(color(0.85, 0.62, 0.3), 0.35, 1.0);
    double t = 10, depth = 6;
    double x0 = cx - w / 2, x1 = cx + w / 2, y0 = bottom, y1 = bottom + h;
    world.add(box(point3(x0 - t, y0 - t, z - depth), point3(x1 + t, y0, z), frame));
    world.add(box(point3(x0 - t, y1, z - depth), point3(x1 + t, y1 + t, z), frame));
    world.add(box(point3(x0 - t, y0, z - depth), point3(x0, y1, z), frame));
    world.add(box(point3(x1, y0, z - depth), point3(x1 + t, y1, z), frame));
}

static void add_foucault_pendulum(hittable_list& world) {
    point3 pivot(400, room_h, 560);
    double length = 412;
    double theta_open = 0.10, theta_close = 0.145;

    auto swing = [&](double d, double theta) {
        return pivot + vec3(d * std::sin(theta), -d * std::cos(theta), 0);
    };

    auto cable = make_shared<metal>(color(0.6, 0.6, 0.62), 0.3);
    double bead = 2.0;
    for (double d = 0; d < length - 20; d += bead * 1.6)
        world.add(make_shared<sphere>(swing(d, theta_open), swing(d, theta_close), bead, cable));

    auto brass = make_shared<microfacet>(color(0.92, 0.72, 0.42), 0.18, 1.0);
    world.add(make_shared<sphere>(swing(length, theta_open), swing(length, theta_close), 24, brass));

    auto peg = make_shared<microfacet>(color(0.6, 0.08, 0.06), 0.4, 0.0);
    const int pegs = 18;
    for (int i = 0; i < pegs; i++) {
        double a = 2 * pi * i / pegs;
        point3 base(pivot.x() + 105 * std::cos(a), 0, pivot.z() + 105 * std::sin(a));
        world.add(box(base - vec3(3, 0, 3), base + vec3(3, 22, 3), peg));
    }
    auto bronze_plate = make_shared<microfacet>(color(0.55, 0.38, 0.2), 0.5, 1.0);
    world.add(make_shared<sphere>(point3(pivot.x(), -995, pivot.z()), 1000, bronze_plate));
}

static void add_exhibits(hittable_list& world) {
    auto marble = make_shared<lambertian>(make_shared<noise_texture>(0.12, 0.03));

    world.add(pedestal(600, 750, 90, 110, 20, marble));
    auto gold = make_shared<microfacet>(color(1.0, 0.78, 0.34), 0.22, 1.0);
    shared_ptr<hittable> bunny = load_obj("assets/bunny.obj", gold, 800.0, vec3(13.4, -26.4, 1.2));
    world.add(placed(bunny, 235, vec3(600, 110, 750)));

    world.add(pedestal(200, 750, 90, 110, -20, marble));
    world.add(placed(bunny, 305, vec3(200, 110, 750)));

    world.add(pedestal(645, 450, 80, 95, -10, marble));
    auto earth = make_shared<lambertian>(make_shared<image_texture>("assets/earthmap.jpg"));
    auto stand = make_shared<microfacet>(color(0.85, 0.62, 0.3), 0.3, 1.0);
    world.add(make_shared<sphere>(point3(645, 101, 450), 6, stand));
    world.add(make_shared<sphere>(point3(645, 155, 450), 50, earth));

    world.add(pedestal(155, 450, 70, 100, 30, marble));
    world.add(make_shared<sphere>(point3(155, 138, 450), 38, make_shared<dielectric>(1.5)));
}

static void museum(int samples_per_pixel) {
    hittable_list world;
    auto lights = make_shared<hittable_list>();

    add_room(world, *lights);
    add_world_map(world);
    add_foucault_pendulum(world);
    add_exhibits(world);

    auto hall_air = box(point3(1, 1, 1), point3(room_w - 1, room_h - 1, room_d - 1),
                        shared_ptr<material>());
    world.add(make_shared<constant_medium>(hall_air, 0.00018, color(1, 1, 1)));

    world = hittable_list(make_shared<bvh_node>(world));

    camera cam;

    cam.aspect_ratio      = 3.0 / 2.0;
    cam.image_width       = 1200;
    cam.samples_per_pixel = samples_per_pixel;
    cam.max_depth         = 40;
    cam.env               = make_shared<solid_environment>(color(0, 0, 0));

    cam.vfov     = 52;
    cam.lookfrom = point3(400, 180, 30);
    cam.lookat   = point3(400, 160, 600);
    cam.vup      = vec3(0, 1, 0);

    cam.defocus_angle = 0.35;
    cam.focus_dist    = 420;

    cam.tone_mapping = tone_mapper::aces;
    cam.gamma        = 0;
    cam.exposure     = 1.3;

    cam.render(world, lights);
}

int main(int argc, char** argv) {
    int samples_per_pixel = argc > 1 ? std::stoi(argv[1]) : 500;
    museum(samples_per_pixel);
    return 0;
}
