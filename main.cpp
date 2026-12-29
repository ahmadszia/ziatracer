#include "rt.h"

#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"


#include "camera.h"
using namespace std;
//using a function that given a ray, it will return the color


//todo for anti alising:

//generate x random pixels within the square up till half of the neighbouring pixels
//in this range
int main() {

    hittable_list world;
    world.add(make_shared<sphere>(point3(0, 0, -3), 0.5));
    world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));
    camera cam; 
    cam.image_width = 400;
    cam.sample_per_pixel = 100;
    cam.render(world);
}