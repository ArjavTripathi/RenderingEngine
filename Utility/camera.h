#pragma once

#include "Color.h"
#include "hittable.h"
#include "environment.h"

#include <memory>


class camera {
    public:
        double aspect_ratio = 1.0;  
        int    image_width  = 100;
        int    samples_per_pixel = 10;
        int    max_depth         = 10;   // max ray bounces into the scene

        double vfov     = 90;                 // vertical field of view, in degrees
        point3 lookfrom = point3(0, 0, 0);    // camera position
        point3 lookat   = point3(0, 0, -1);   // point the camera looks at
        vec3   vup      = vec3(0, 1, 0);      // camera-relative "up"

        double defocus_angle = 0;   // variation angle of rays through each pixel (0 = no blur)
        double focus_dist    = 10;  // distance from lookfrom to the plane of perfect focus

        // Light for rays that escape the scene. Null means the default sky gradient.
        std::shared_ptr<environment> env;

        void render(const hittable& world);
    private:
        int    image_height;  
        point3 center;     
        double pixel_samples_scale;   
        point3 pixel00_loc;    
        vec3   pixel_delta_u;  
        vec3   pixel_delta_v;  
        vec3   u, v, w;                // camera frame basis vectors
        vec3   defocus_disk_u;         // defocus disk horizontal radius
        vec3   defocus_disk_v;         // defocus disk vertical radius


        void initialize();
        color ray_color(const ray& r, int depth, const hittable& world);
        ray get_ray(int i, int j) const;
        vec3 sample_square() const;
        point3 defocus_disk_sample() const;
};
