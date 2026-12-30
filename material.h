#include "hittable.h"

class material {
    public:
        virtual ~material() = default;
        virtual bool scatter(
            const ray& r_in, const hit_record& rec, color& attenuation, ray& scattered
        ) const {
            return false;
        }
};

class lambertian: public material {
    public:
        lambertian(const color& albedo) : albedo(albedo) {}
        bool scatter(const ray& ray_in, const hit_record& rec, color& attenuation, ray& scattered) const override{
            auto scatter_direction = rec.normal + random_unit_vector();
            if (vec3::near_zero(scatter_direction)) {
                scatter_direction = rec.normal;
            }
            attenuation = albedo;
            scattered = ray(rec.p, scatter_direction);
            return true;
        }
    private:
        color albedo;

};

class metal: public material {
    public: 
        metal(const color& albedo, const double& fuzz) : albedo(albedo), fuzz(fuzz < 1 ? fuzz : 1) {}
        bool scatter(const ray& ray_in, const hit_record& rec, color& attenuation, ray& scattered) const override{
            auto reflection_direction = reflect(ray_in.direction(), rec.normal);
            attenuation = albedo;
            scattered = ray(rec.p, reflection_direction + fuzz * random_unit_vector());
            //if the fuzz happens to be beneath the surface, dot product can be negative
            return dot(scattered.direction(), rec.normal) > 0;
        }
    private:
        color albedo;
        double fuzz;
};

class dielectric: public material {
    public:
        dielectric(double refraction_index) : refraction_index(refraction_index) {}
        bool scatter(const ray& ray_in, const hit_record& rec, color& attenuation, ray& scattered) const override{
            attenuation = color(1.0, 1.0, 1.0);
            double ri = rec.front_face ? (1.0 / refraction_index) : refraction_index;
            auto unit_direction = unit_vector(ray_in.direction());
            double cos_theta = std::fmin(dot(-unit_direction, rec.normal), 1.0);
            double sin_theta = std::sqrt(1 - cos_theta * cos_theta);

            bool cannot_refract = ri * sin_theta > 1.0;
            vec3 direction;
            if (cannot_refract || reflectance(cos_theta, ri) > random_double())
                direction = reflect(unit_direction, rec.normal);
            else
                direction = refract(unit_direction, rec.normal, ri);

            scattered = ray(rec.p, direction);
            return true;
        }
    private:
        double refraction_index;

        static double reflectance(double cosine, double refraction_ratio) {
            auto r0 = (1.0 - refraction_ratio) / (1.0 + refraction_ratio);
            r0 *= r0;
            return r0 + (1.0 - r0) * std::pow(1.0 - cosine, 5);
        }
};