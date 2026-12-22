#pragma once
#include "ray.h"

class hit_record {
    public:
        double t; //t for the vector line
        point3 p; //the point where line collides
        vec3 normal; //the normal
};

class hittable {
    //base class
    virtual ~hittable() = default; //ensuring that the derived class is always referred to
    virtual bool hit(const ray& r, double tmin, double tmax, hit_record &rec) const = 0; 
};