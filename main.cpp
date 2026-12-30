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
    hittable_list world;
    // auto matte_white = make_shared<lambertian>(color(0.78, 0.78, 0.78));
    // auto terracotta = make_shared<lambertian>(color(0.62, 0.31, 0.24));
    // auto green = make_shared<lambertian>(color(0.12, 0.45, 0.18));
    // auto blue = make_shared<lambertian>(color(0.16, 0.28, 0.64));
    // auto red = make_shared<lambertian>(color(0.65, 0.08, 0.08));
    // auto dark_neutral = make_shared<lambertian>(color(0.35, 0.30, 0.26));

    // auto silver = make_shared<metal>(color(0.95, 0.93, 0.88));
    // auto gold = make_shared<metal>(color(0.83, 0.68, 0.35));
    // auto copper = make_shared<metal>(color(0.72, 0.45, 0.25));
    // auto chrome = make_shared<metal>(color(0.80, 0.85, 0.90));
    // auto brushed_steel = make_shared<metal>(color(0.55, 0.58, 0.62));

    // auto material_ground = green; 
    // auto material_center = blue;
    // auto material_left = chrome;
    // auto material_right = copper;

    // world.add(make_shared<sphere>(point3( 0.0, -100.5, -1.0), 100.0, material_ground));
    // world.add(make_shared<sphere>(point3( 0.0,    0.0, -1.2),   0.5, material_center));
    // world.add(make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.5, material_left));
    // world.add(make_shared<sphere>(point3( 1.0,    0.0, -1.0),   0.5, material_right));
      auto material_ground = make_shared<lambertian>(color(0.8, 0.8, 0.0));
    auto material_center = make_shared<lambertian>(color(0.1, 0.2, 0.5));
    auto material_left   = make_shared<dielectric>(1.50);
    auto material_right  = make_shared<metal>(color(0.8, 0.6, 0.2), 1.0);

    world.add(make_shared<sphere>(point3( 0.0, -100.5, -1.0), 100.0, material_ground));
    world.add(make_shared<sphere>(point3( 0.0,    0.0, -1.2),   0.5, material_center));
    world.add(make_shared<sphere>(point3(-1.0,    0.0, -1.0),   0.5, material_left));
    world.add(make_shared<sphere>(point3( 1.0,    0.0, -1.0),   0.5, material_right));
    camera cam; 
    cam.image_width = 400;
    cam.sample_per_pixel = 100;
    cam.max_depth = 50;


    cam.vfov = 20;
    cam.lookfrom = point3(-2, 2, 1);
    cam.lookat = point3(0, 0, -1);
    cam.defocus_angle = 10;
    cam.focus_dist = 3.4;
    cam.render(world);
}