#pragma once

#include "Color.h"
#include "hittable.h"


class camera {
    public:
        double aspect_ratio = 1.0;  
        int    image_width  = 100;
        int    samples_per_pixel = 10;

        void render(const hittable& world);
    private:
        int    image_height;  
        point3 center;     
        double pixel_samples_scale;   
        point3 pixel00_loc;    
        vec3   pixel_delta_u;  
        vec3   pixel_delta_v;  


        void initialize();
        color ray_color(const ray& r, const hittable& world);
        ray get_ray(int i, int j) const;
        vec3 sample_square() const;
};
