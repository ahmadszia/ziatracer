#pragma once
#include "hittable.h"
#include "vec3.h"

class sphere : public hittable {
    //a sphere needs center, radius
    public:
        sphere(const point3& center, double radius) : center(center) radius(std::fmax(0, radius)) {} 
        //checking if a sphere has been hit
            bool hit(const ray& r, double tmin, double tmax, hit_record& rec) const override {
                /*
                here, the origin point of the ray is Q, and the direction vector of the line is d
                using the quadratic equation, we are able to derive an equation to figure out
                the values of t where the ray will (or won't) intersect the sphere

                the formula is simplified using that fact that a dot of the vector with itself is 
                equal to its length squared, using a simplified quadratic formula

                will create another vector X for Q - center

                */
               auto P = r.origin();
               auto d = r.direction();
               auto X = Q - center;

               //setting variables for determinant
               auto a = d.length_squared();
               auto h = dot(d, X);
               auto c = X.length_squared() - radius * radius;

               auto discriminant = h * h - a * c;
               auto t = (-h + sqrt(discriminant));
               if (t < tmin && t > tmax) {
                return false;
               }

               rec.t = t;
               rec.p = r.at(t);
               vec3 outward_normal = (rec.p - center) / radius;
               rec.set_face_normal(r, outward_normal);
               return true;
            }

        }
    
    private:
        point3 center;
        double radius;
}