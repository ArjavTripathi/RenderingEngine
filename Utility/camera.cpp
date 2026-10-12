#include "camera.h"
#include "utilityfunctions.h"
#include "material.h"
#include "vec3util.h"

#include <iostream>
#include <vector>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

color camera::ray_color(const ray& r, int depth, const hittable& world) {
    if (depth <= 0) return color(0, 0, 0);

    hitRecord rec;
    if (world.hit(r, interval(0.001, infinity), rec)) {
        ray scattered;
        color attenuation;
        if (rec.mat && rec.mat->scatter(r, rec, attenuation, scattered))
            return attenuation * ray_color(scattered, depth - 1, world);
        return color(0, 0, 0);
    }

    return env ? env->value(r.getDirection()) : sky_gradient().value(r.getDirection());
}

void camera::initialize(){
    image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    pixel_samples_scale = 1.0 / samples_per_pixel;

    center = lookfrom;

    auto theta = degrees_to_radians(vfov);
    auto h = std::tan(theta / 2);
    auto viewport_height = 2 * h * focus_dist;
    auto viewport_width = viewport_height * (double(image_width)/image_height);

    w = (lookfrom - lookat).normalize();
    u = cross(vup, w).normalize();
    v = cross(w, u);

    auto viewport_u = u * viewport_width;
    auto viewport_v = (-v) * viewport_height;

    pixel_delta_u = viewport_u / image_width;
    pixel_delta_v = viewport_v / image_height;

    auto viewport_upper_left =
        center - (w * focus_dist) - viewport_u/2 - viewport_v/2;
    pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

    auto defocus_radius = focus_dist * std::tan(degrees_to_radians(defocus_angle / 2));
    defocus_disk_u = u * defocus_radius;
    defocus_disk_v = v * defocus_radius;
}

void camera::render(const hittable& world) {
    initialize();

    const int channels = 3;
    std::vector<unsigned char> pixels(image_width * image_height * channels);

    for (int j = 0; j < image_height; j++) {
        std::clog << "\rScanlines remaining: " << (image_height - j) << ' ' << std::flush;
        for (int i = 0; i < image_width; i++) {
            color pixel_color(0,0,0);
            for (int sample = 0; sample < samples_per_pixel; sample++) {
                ray r = get_ray(i, j);
                pixel_color = pixel_color + ray_color(r, max_depth, world);
            }
            int pixel_index = (j * image_width + i) * channels;
            write_color(&pixels[pixel_index], pixel_samples_scale * pixel_color);
        }
    }

    std::clog << "\rDone.                 \n";

    const char* output_filename = "image.png";
    if (!stbi_write_png(output_filename, image_width, image_height, channels,
                         pixels.data(), image_width * channels)) {
        std::cerr << "Failed to write " << output_filename << '\n';
        return;
    }

    std::clog << "Wrote " << output_filename << '\n';
}

ray camera::get_ray(int i, int j) const {
    auto offset = sample_square();
    auto pixel_sample = pixel00_loc
                        + ((i + offset.x()) * pixel_delta_u)
                        + ((j + offset.y()) * pixel_delta_v);

    auto ray_origin = (defocus_angle <= 0) ? center : defocus_disk_sample();
    auto ray_direction = pixel_sample - ray_origin;

    return ray(ray_origin, ray_direction);
}

vec3 camera::sample_square() const {
    return vec3(random_double() - 0.5, random_double() - 0.5, 0);
}

point3 camera::defocus_disk_sample() const {
    auto p = random_in_unit_disk();
    return center + (p.x() * defocus_disk_u) + (p.y() * defocus_disk_v);
}
