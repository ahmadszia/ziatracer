#include "rt.h"

#include "hittable.h"
#include "hittable_list.h"
#include "sphere.h"


#include "camera.h"
using namespace std;
//using a function that given a ray, it will return the color

int main() {

    hittable_list world;
    world.add(make_shared<sphere>(point3(0, 0, -1), 0.5));
    world.add(make_shared<sphere>(point3(0, -100.5, -1), 100));
    camera cam; 
    cam.image_width = 1280;
    cam.render(world);
}