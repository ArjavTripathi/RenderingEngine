#pragma once

#include "Color.h"
#include "rtw_image.h"

#include <string>
#include <vector>

class environment {
    public:
        virtual ~environment() = default;
        virtual color value(const vec3& direction) const = 0;

        virtual bool can_sample() const { return false; }
        virtual double pdf_value(const vec3&) const { return 0; }
        virtual vec3 sample_direction() const { return vec3(0, 1, 0); }
};

class sky_gradient : public environment {
    public:
        color value(const vec3& direction) const override;
};

class procedural_sky : public environment {
    public:
        procedural_sky(const vec3& sun_direction, double sun_intensity = 25.0)
            : sun_dir(sun_direction.normalize()), sun_intensity(sun_intensity) {}
        color value(const vec3& direction) const override;

    private:
        vec3 sun_dir;
        double sun_intensity;
};

class solid_environment : public environment {
    public:
        solid_environment(const color& c) : c(c) {}
        color value(const vec3& direction) const override { return c; }

    private:
        color c;
};

class image_environment : public environment {
    public:
        image_environment(const std::string& filename, double intensity = 1.0);
        color value(const vec3& direction) const override;

        bool can_sample() const override { return total_weight > 0; }
        double pdf_value(const vec3& direction) const override;
        vec3 sample_direction() const override;

    private:
        rtw_image image;
        double intensity;

        std::vector<double> weights;
        std::vector<double> marginal_cdf;
        std::vector<double> conditional_cdf;
        double total_weight = 0;

        void build_distribution();
        void pixel_of(const vec3& direction, int& i, int& j, double& sin_theta) const;
};
