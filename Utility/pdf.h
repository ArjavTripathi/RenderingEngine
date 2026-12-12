#pragma once

#include <memory>

#include "Vec3.h"
#include "environment.h"
#include "hittable.h"
#include "onb.h"

class pdf {
    public:
        virtual ~pdf() = default;

        virtual double value(const vec3& direction) const = 0;
        virtual vec3 generate() const = 0;
};

class sphere_pdf : public pdf {
    public:
        sphere_pdf() {}

        double value(const vec3& direction) const override;
        vec3 generate() const override;
};

class cosine_pdf : public pdf {
    public:
        cosine_pdf(const vec3& w) : uvw(w) {}

        double value(const vec3& direction) const override;
        vec3 generate() const override;

    private:
        onb uvw;
};

class hittable_pdf : public pdf {
    public:
        hittable_pdf(const hittable& objects, const point3& origin)
            : objects(objects), origin(origin) {}

        double value(const vec3& direction) const override;
        vec3 generate() const override;

    private:
        const hittable& objects;
        point3 origin;
};

class environment_pdf : public pdf {
    public:
        environment_pdf(const environment& env) : env(env) {}

        double value(const vec3& direction) const override { return env.pdf_value(direction); }
        vec3 generate() const override { return env.sample_direction(); }

    private:
        const environment& env;
};

class mixture_pdf : public pdf {
    public:
        mixture_pdf(std::shared_ptr<pdf> p0, std::shared_ptr<pdf> p1, double w0 = 0.5) : w0(w0) {
            p[0] = p0;
            p[1] = p1;
        }

        double value(const vec3& direction) const override;
        vec3 generate() const override;

    private:
        std::shared_ptr<pdf> p[2];
        double w0;
};

class ggx_pdf : public pdf {
    public:
        ggx_pdf(const vec3& n, const vec3& wo, double alpha) : uvw(n), wo(wo), alpha(alpha) {}

        double value(const vec3& direction) const override;
        vec3 generate() const override;

        static double D(double n_dot_h, double alpha);

    private:
        onb uvw;
        vec3 wo;
        double alpha;
};
