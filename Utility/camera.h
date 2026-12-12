#pragma once

#include "Color.h"
#include "hittable.h"
#include "environment.h"
#include "tonemap.h"

#include <memory>
#include <vector>

class camera {
    public:
        double aspect_ratio = 1.0;
        int    image_width  = 100;
        int    samples_per_pixel = 10;
        int    max_depth         = 10;

        double vfov     = 90;
        point3 lookfrom = point3(0, 0, 0);
        point3 lookat   = point3(0, 0, -1);
        vec3   vup      = vec3(0, 1, 0);

        double defocus_angle = 0;
        double focus_dist    = 10;

        std::shared_ptr<environment> env;

        tone_mapper tone_mapping = tone_mapper::clamp;
        double exposure         = 1.0;
        bool   auto_exposure    = false;
        double white_point      = 0;
        double gamma            = 2.0;
        bool   write_hdr        = true;

        void render(const hittable& world, std::shared_ptr<hittable> lights = nullptr);
    private:
        int    image_height;
        point3 center;
        double pixel_samples_scale;
        point3 pixel00_loc;
        vec3   pixel_delta_u;
        vec3   pixel_delta_v;
        vec3   u, v, w;
        vec3   defocus_disk_u;
        vec3   defocus_disk_v;

        void initialize();
        void write_images(const std::vector<float>& hdr) const;
        color ray_color(const ray& r, int depth, const hittable& world, const hittable* lights);
        ray get_ray(int i, int j) const;
        vec3 sample_square() const;
        point3 defocus_disk_sample() const;
        void denoise(std::vector<float>& hdr, int width, int height);
};
