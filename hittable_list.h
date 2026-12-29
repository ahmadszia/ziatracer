#pragma once
#include<vector>


class hittable_list : public hittable {
    public:
        std::vector<shared_ptr<hittable>> objects;

        hittable_list() {}
        hittable_list(shared_ptr<hittable> obj) {add(obj);}

        void clear() {objects.clear();}
        void add(const shared_ptr<hittable> &x) {objects.push_back(x);}

        bool hit(const ray& r, interval ray_t, hit_record &rec) const override {
            hit_record temprec;
            bool hit_anything = false;
            double tval = ray_t.max;

            for (auto &x: objects) {
                if (x->hit(r, interval(ray_t.min, tval), temprec)) {
                    rec = temprec;
                    tval = rec.t; 
                    hit_anything = true;
                }
            }
            return hit_anything;
        }
};