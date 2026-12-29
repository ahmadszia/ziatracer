#pragma once
class material;
class hit_record {
    public:
        double t; //t for the vector line
        point3 p; //the point where line collides
        vec3 normal; //the normal
        bool front_face;
        shared_ptr<material> mat;

        void set_face_normal(const ray &r, const vec3 &outward_normal) {
            front_face = dot(r.direction(), outward_normal) < 0;
            normal = front_face ? outward_normal : -outward_normal;
        }
};

class hittable {
    //base class
    public:
        virtual ~hittable() = default; //ensuring that the derived class is always referred to
        virtual bool hit(const ray& r, interval ray_t, hit_record &rec) const = 0;
};