#include <iostream>
#include "vec3.h"
#include "color.h"
using namespace std;
int main() {
    vec3 test;
    cout << test.x() << endl;
    int image_width = 256;
    int image_height = 256;

    cout << "P3\n" << image_width << ' ' << image_height << "\n255\n";

    for (int j = 0; j < image_height; j++) {
        for (int i = 0; i < image_width; i++) {
            //need to setup sthing for debugging
            double rval = double(i) / (image_width - 1);
            double gval = 0;
            double bval = double(i) / (image_height - 1);
            color pixel_color = color(rval, gval, bval);
            write_color(cout, pixel_color);
        }
    }
}