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
    auto ground = make_shared<lambertian>(color(0.32, 0.31, 0.28));
    auto glass = make_shared<dielectric>(1.50);
    auto crystal = make_shared<dielectric>(1.70);
    auto hollow_glass = make_shared<dielectric>(1.50);
    auto gold = make_shared<metal>(color(0.83, 0.68, 0.35), 0.12);
    auto copper = make_shared<metal>(color(0.72, 0.42, 0.25), 0.28);
    auto chrome = make_shared<metal>(color(0.78, 0.82, 0.88), 0.03);
    auto brushed_steel = make_shared<metal>(color(0.55, 0.58, 0.62), 0.42);
    auto blue = make_shared<lambertian>(color(0.08, 0.22, 0.62));
    auto red = make_shared<lambertian>(color(0.68, 0.10, 0.08));

    world.add(make_shared<sphere>(point3(0.0, -100.5, -1.0), 100.0, ground));

    world.add(make_shared<sphere>(point3(-2.25, 0.75, -2.0), 0.75, gold));
    world.add(make_shared<sphere>(point3(-0.85, 0.78, -2.2), 0.78, glass));
    world.add(make_shared<sphere>(point3(0.75, 0.82, -2.35), 0.82, chrome));
    world.add(make_shared<sphere>(point3(2.15, 0.65, -2.15), 0.65, copper));

    world.add(make_shared<sphere>(point3(-1.65, 0.48, 0.15), 0.48, crystal));
    world.add(make_shared<sphere>(point3(0.05, 0.52, -0.10), 0.52, brushed_steel));
    world.add(make_shared<sphere>(point3(1.55, 0.42, 0.05), 0.42, blue));
    world.add(make_shared<sphere>(point3(2.55, 0.32, 0.35), 0.32, red));

    world.add(make_shared<sphere>(point3(-0.15, 0.72, -4.35), 0.72, hollow_glass));
    world.add(make_shared<sphere>(point3(-0.15, 0.72, -4.35), -0.60, hollow_glass));

    world.add(make_shared<sphere>(point3(-2.70, 0.23, -4.15), 0.23, chrome));
    world.add(make_shared<sphere>(point3(-2.10, 0.18, -4.55), 0.18, red));
    world.add(make_shared<sphere>(point3(1.15, 0.22, -4.85), 0.22, gold));
    world.add(make_shared<sphere>(point3(2.15, 0.16, -5.35), 0.16, blue));
    world.add(make_shared<sphere>(point3(3.05, 0.13, -5.75), 0.13, copper));

    camera cam; 
    cam.image_width = 800;
    cam.sample_per_pixel = 150;
    cam.max_depth = 50;


    cam.vfov = 38;
    cam.lookfrom = point3(0.0, 2.6, 6.2);
    cam.lookat = point3(0.0, 0.45, -2.0);
    cam.defocus_angle = 2.2;
    cam.focus_dist = 8.5;
    cam.render(world);
}