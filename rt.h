#pragma once

#include <cmath>
#include <iostream>
#include <limits>
#include <memory>
#include <cstdlib>

using std::make_shared;
using std::shared_ptr;
using std::cout;
using std::clog;


const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;


inline double degrees_to_radians(double degrees) {
    return degrees * pi / 180.0;
}

//these utility functions will behave without user defined classes, so that we can use them in any of the
//user defined classes without having any trouble

inline double random_double() {
    //generating a random value [0, 1)
    return std::rand() / (RAND_MAX + 1.0);
}

inline double random_double(double min, double max) {
    //creating a random number for [min, max)
    return min + (max - min) * random_double();
}


#include "limits.h"
#include "interval.h"

#include "color.h"
#include "ray.h"
#include "vec3.h"