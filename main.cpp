#include "rt.h"

#include "hittable.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"


#include "camera.h"
using namespace std;
//using a function that given a ray, it will return the color

//generate x random pixels within the square up till half of the neighbouring pixels
//in this range
int main() {
    auto matte_white = make_shared<lambertian>(color(0.78, 0.78, 0.78));
    auto terracotta = make_shared<lambertian>(color(0.62, 0.31, 0.24));
    auto green = make_shared<lambertian>(color(0.12, 0.45, 0.18));
    auto blue = make_shared<lambertian>(color(0.16, 0.28, 0.64));
    auto red = make_shared<lambertian>(color(0.65, 0.08, 0.08));
    auto dark_neutral = make_shared<lambertian>(color(0.35, 0.30, 0.26));

    auto silver = make_shared<metal>(color(0.95, 0.93, 0.88));
    auto gold = make_shared<metal>(color(0.83, 0.68, 0.35));
    auto copper = make_shared<metal>(color(0.72, 0.45, 0.25));
    auto chrome = make_shared<metal>(color(0.80, 0.85, 0.90));
    auto brushed_steel = make_shared<metal>(color(0.55, 0.58, 0.62));

    hittable_list world;
    camera cam; 
    cam.image_width = 400;
    cam.sample_per_pixel = 100;
    cam.render(world);
}