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
            scattered = ray(rec.p, (fuzz * random_unit_vector) + reflection_direction);
            //if the fuzz happens to be beneath the surface, dot product can be negative
            return (dot(scattered, rec.normal) > 0);
        }
    private:
        color albedo;
        double fuzz;
};