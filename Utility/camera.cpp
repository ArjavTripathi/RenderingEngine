#include "camera.h"

#include "raytracingutil.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

color camera::ray_color(const ray& r, const hittable& world) {
    hitRecord rec;
    if (world.hit(r, interval(0, infinity), rec)) {
        return 0.5 * (rec.normal + color(1,1,1));
    }

    vec3 unit_direction = r.getDirection().normalize();
    auto a = 0.5*(unit_direction.y() + 1.0);
    return (1.0-a)*color(1.0, 1.0, 1.0) + a*color(0.5, 0.7, 1.0);
}

void camera::initialize(){
    image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    pixel_samples_scale = 1.0 / samples_per_pixel;

    center = point3(0, 0, 0);

    auto focal_length = 1.0;
    auto viewport_height = 2.0;
    auto viewport_width = viewport_height * (double(image_width)/image_height);

    auto viewport_u = vec3(viewport_width, 0, 0);
    auto viewport_v = vec3(0, -viewport_height, 0);

    pixel_delta_u = viewport_u / image_width;
    pixel_delta_v = viewport_v / image_height;

    auto viewport_upper_left =
        center - vec3(0, 0, focal_length) - viewport_u/2 - viewport_v/2;
    pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);

        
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
                pixel_color = pixel_color + ray_color(r, world);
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

    auto ray_origin = center;
    auto ray_direction = pixel_sample - ray_origin;

    return ray(ray_origin, ray_direction);
}

vec3 camera::sample_square() const {
    return vec3(random_double() - 0.5, random_double() - 0.5, 0);
}