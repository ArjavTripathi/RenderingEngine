#include "camera.h"
#include "utilityfunctions.h"
#include "material.h"
#include "vec3util.h"

#include <algorithm>
#include <atomic>
#include <cmath>
#include <iostream>
#include <mutex>
#include <thread>
#include <vector>
#include <OpenImageDenoise/oidn.hpp>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

void camera::denoise(std::vector<float>& hdr, int width, int height){
    oidn::DeviceRef device = oidn::newDevice(oidn::DeviceType::CPU);
    device.commit();

    size_t bytes = hdr.size() * sizeof(float);
    oidn::BufferRef buffer = device.newBuffer(bytes);
    buffer.write(0, bytes, hdr.data());
    oidn::FilterRef filter = device.newFilter("RT");
    filter.setImage("color", buffer, oidn::Format::Float3, width, height);
    filter.setImage("output", buffer, oidn::Format::Float3, width, height);
    filter.set("hdr", true);
    filter.commit();
    filter.execute();

    buffer.read(0, bytes, hdr.data());
    

    const char* message;
    if (device.getError(message) != oidn::Error::None)
        std::cerr << "OIDN: " << message << '\n';
}

color camera::ray_color(const ray& r, int depth, const hittable& world, const hittable* lights) {
    if (depth <= 0) return color(0, 0, 0);

    hitRecord rec;
    if (!world.hit(r, interval(0.001, infinity), rec))
        return env ? env->value(r.getDirection()) : sky_gradient().value(r.getDirection());

    if (!rec.mat) return color(0, 0, 0);

    color color_from_emission = rec.mat->emitted(rec.u, rec.v, rec.p);

    scatter_record srec;
    if (!rec.mat->scatter(r, rec, srec))
        return color_from_emission;

    if (srec.skip_pdf)
        return color_from_emission
             + srec.attenuation * ray_color(srec.skip_pdf_ray, depth - 1, world, lights);

    std::shared_ptr<pdf> light_pdf;
    if (lights)
        light_pdf = std::make_shared<hittable_pdf>(*lights, rec.p);
    if (env && env->can_sample()) {
        auto env_pdf = std::make_shared<environment_pdf>(*env);
        light_pdf = light_pdf ? std::make_shared<mixture_pdf>(light_pdf, env_pdf) : std::shared_ptr<pdf>(env_pdf);
    }

    ray scattered;
    double pdf_value;
    if (light_pdf) {
        mixture_pdf p(light_pdf, srec.pdf_ptr);
        scattered = ray(rec.p, p.generate(), r.getTime());
        pdf_value = p.value(scattered.getDirection());
    } else {
        scattered = ray(rec.p, srec.pdf_ptr->generate(), r.getTime());
        pdf_value = srec.pdf_ptr->value(scattered.getDirection());
    }

    if (pdf_value <= 0) return color_from_emission;

    color f_cos = rec.mat->brdf_cos(r, rec, srec, scattered);
    color sample_color = ray_color(scattered, depth - 1, world, lights);
    color color_from_scatter = (f_cos * sample_color) / pdf_value;

    return color_from_emission + color_from_scatter;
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

void camera::render(const hittable& world, std::shared_ptr<hittable> lights) {
    initialize();

    const int channels = 3;
    std::vector<float> hdr(size_t(image_width) * image_height * channels);

    std::atomic<int> next_row{0};
    std::atomic<int> rows_done{0};
    std::mutex log_mutex;

    auto worker = [&]() {
        while (true) {
            int j = next_row.fetch_add(1);
            if (j >= image_height) break;

            for (int i = 0; i < image_width; i++) {
                color pixel_color(0,0,0);
                for (int sample = 0; sample < samples_per_pixel; sample++) {
                    ray r = get_ray(i, j);
                    color c = ray_color(r, max_depth, world, lights.get());
                    if (c.x() != c.x() || c.y() != c.y() || c.z() != c.z())
                        continue;
                    constexpr double max_sample_lum = 10.0;
                    double lum = luminance(c);
                    if (lum > max_sample_lum) {
                        c = c * (max_sample_lum / lum);
                    }
                    pixel_color = pixel_color + c;
                }
                color c = pixel_samples_scale * pixel_color;
                size_t pixel_index = (size_t(j) * image_width + i) * channels;
                hdr[pixel_index + 0] = float(c.x() == c.x() ? c.x() : 0.0);
                hdr[pixel_index + 1] = float(c.y() == c.y() ? c.y() : 0.0);
                hdr[pixel_index + 2] = float(c.z() == c.z() ? c.z() : 0.0);
            }

            int done = ++rows_done;
            std::lock_guard<std::mutex> lock(log_mutex);
            std::clog << "\rScanlines remaining: " << (image_height - done) << ' ' << std::flush;
        }
    };

    unsigned thread_count = std::max(1u, std::thread::hardware_concurrency());
    std::clog << "Rendering with " << thread_count << " threads\n";

    std::vector<std::thread> threads;
    for (unsigned t = 0; t < thread_count; t++) threads.emplace_back(worker);
    for (auto& t : threads) t.join();

    std::clog << "\rDone.                 \n";

    denoise(hdr, image_width, image_height);

    write_images(hdr);
}

void camera::write_images(const std::vector<float>& hdr) const {
    const int channels = 3;
    const size_t pixel_count = size_t(image_width) * image_height;

    if (write_hdr) {
        const char* hdr_filename = "image.hdr";
        if (stbi_write_hdr(hdr_filename, image_width, image_height, channels, hdr.data()))
            std::clog << "Wrote " << hdr_filename << '\n';
        else
            std::cerr << "Failed to write " << hdr_filename << '\n';
    }

    double scale = exposure;
    if (auto_exposure) {
        double log_sum = 0;
        for (size_t p = 0; p < pixel_count; p++) {
            color c(hdr[3*p], hdr[3*p+1], hdr[3*p+2]);
            log_sum += std::log(1e-4 + std::max(0.0, luminance(c)));
        }
        double log_avg = std::exp(log_sum / pixel_count);
        scale *= 0.18 / log_avg;
        std::clog << "Auto exposure: x" << scale << '\n';
    }

    double white = white_point;
    if (tone_mapping == tone_mapper::reinhard && white <= 0) {
        white = 0;
        for (size_t p = 0; p < pixel_count; p++)
            white = std::max(white, luminance(color(hdr[3*p], hdr[3*p+1], hdr[3*p+2])) * scale);
        if (white <= 0) white = 1;
    }

    std::vector<unsigned char> pixels(pixel_count * channels);
    for (size_t p = 0; p < pixel_count; p++) {
        color c = color(hdr[3*p], hdr[3*p+1], hdr[3*p+2]) * scale;
        c = tone_map(c, tone_mapping, white);

        double rgb[3] = {c.x(), c.y(), c.z()};
        for (int k = 0; k < 3; k++) {
            double encoded = std::clamp(gamma_encode(rgb[k], gamma), 0.0, 0.999);
            pixels[3*p + k] = (unsigned char)(int(256 * encoded));
        }
    }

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
    auto ray_time = random_double();

    return ray(ray_origin, ray_direction, ray_time);
}

vec3 camera::sample_square() const {
    return vec3(random_double() - 0.5, random_double() - 0.5, 0);
}

point3 camera::defocus_disk_sample() const {
    auto p = random_in_unit_disk();
    return center + (p.x() * defocus_disk_u) + (p.y() * defocus_disk_v);
}
