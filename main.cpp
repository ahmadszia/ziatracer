#include "rt.h"

#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"
using namespace std;
//using a function that given a ray, it will return the color

color ray_color(const ray& r, const hittable_list &world) {
    hit_record rec;

    if (world.hit(r, 0, infinity, rec)) {
        return 0.5 * (rec.normal + color(1, 1, 1));
    }
    auto unit_direction = unit_vector(r.direction());
    //the unit vector will have a y value between -1 and 1
    //will have to get a vector between 0.0 and 1.0 for all the vectors in the range
    auto a = 0.5 * (unit_direction.y() + 1.0); //noting the progress in y axis
    //will be blending from a white to a blue
    auto starting_color = color(1.0, 1.0, 1.0);
    auto ending_color = color(0.0, 0.0, 1.0);
    return starting_color + a * (ending_color - starting_color);
}
int main() {
    //will be following right handed coordinate system
    //i.e. going away from the viewport results in a more negative value for z
    //aka the +z axis is facing towards me and -z axis is facing towards the viewport
    double aspect_ratio = 16.0/9.0;
    int image_width = 400;
    int image_height = (double) image_width / aspect_ratio;

    hittable_list world;
    world.add(make_shared<sphere>(point3(0, 0, -1), 0.5));
    world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));

    //camera stuff
    double viewport_width = 2.0;
    double focal_length = 1.0;
    //recalculate aspect ratio and use that to figure out the viewport height
    double viewport_height = viewport_width * ((double) image_height / image_width);
    auto camera_center = point3(0, 0, 0);

    //now we need to figure out the viewport
    //first of all break down the viewport plane in two vectors, u and v
    auto viewport_u = vec3(viewport_width, 0, 0);
    auto viewport_v = vec3(0, -viewport_height, 0); //we start from top and then go down

    //now we need to figure out the spacing
    auto viewport_upper_left = camera_center 
                            - vec3(0, 0, focal_length)
                            - viewport_u/2.0
                            - viewport_v/2.0;
    
    
    
    auto pixel_delta_u = viewport_u / image_width;
    auto pixel_delta_v = viewport_v / image_height;

    auto pixel00_loc = viewport_upper_left + 0.5 * (pixel_delta_u + pixel_delta_v);



    cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int j = 0; j < image_height; j++) {
        for (int i = 0; i < image_width; i++) {
            auto pixel_center = pixel00_loc + i * pixel_delta_u + j * pixel_delta_v;
            auto ray_direction = pixel_center - camera_center;
            auto r =  ray(camera_center, ray_direction);
            color pixel_color = ray_color(r, world);
            write_color(cout, pixel_color);
        }
    }
}