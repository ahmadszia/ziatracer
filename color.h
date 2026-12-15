#pragma once
#include "vec3.h"
#include <iostream>

using color = vec3;
//need the code to be slighlty nicer and not stare at vec3 at all times

void write_color(std::ostream& out, const color& pixel_color) {
    double r = pixel_color.x();
    double g = pixel_color.y();
    double b = pixel_color.z();

    int rbyte = int(255.999 * r);
    int gbyte = int(255.999 * g);
    int bbyte = int(255.999 * b);
    out << rbyte << ' ' << gbyte << ' ' << bbyte << '\n';
    //send this shi to the output stream!
}

