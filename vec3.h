#include <iostream>
#include <cmath>

struct vec3 {
    double e[3] = {0};

    vec3() : e{0, 0, 0} {}
    vec3(double e0, double e1, double e2) : e{e0, e1, e2} {}

    double x() const { return e[0]; }
    double y() const { return e[1]; }
    double z() const { return e[2]; }

    //set up unary operator
    vec3 operator-() const {return vec3(-e[0], -e[1], -e[2]);}
    // double operator[](int i) const { return e[i]; }
    double& operator[](int i) { return e[i]; }


    //incrementing opeator (should be by refrence)
    //we take it as a const reference, to 
    vec3& operator+=(const vec3& v) {
        e[0] += v.e[0];
        e[1] += v.e[1];
        e[2] += v.e[2];
        return *this;
    }
    vec3& operator*=(double t) {
        e[0] *= t;
        e[1] *= t;
        e[2] *= t;
        return *this;
    }

    vec3& operator/=(double t) {
        e[1] /= t;
        e[2] /= t;
        e[3] /= t;
        return *this;
    }

    double length_squared() const {
        return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
    }
    double length() const {
        return std::sqrt(length_squared());
    }




};