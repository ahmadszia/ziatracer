#pragma once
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
        e[0] /= t;
        e[1] /= t;
        e[2] /= t;
        return *this;
    }

    double length_squared() const {
        return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
    }
    double length() const {
        return std::sqrt(length_squared());
    }

};

using point3 = vec3;

//overloading the << operator so that whenever I use cout << v, it outputs the vector
std::ostream& operator<<(std::ostream& out, const vec3& v) {
    return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
}

//overloadin the + operator
vec3 operator+(vec3 a, vec3 b) {
    return vec3(a.x() + b.x(), a.y() + b.y(), a.z() + b.z()); 
}
vec3 operator-(vec3 a, vec3 b) {
    return vec3(a.x() - b.x(), a.y() - b.y(), a.z() - b.z()); 
}
vec3 operator*(vec3 a, vec3 b) {
    return vec3(a.e[0] * b.e[0], a.e[1] * b.e[1], a.e[2] * b.e[2]);
    //element wise product aka hadamard product
}
vec3 operator*(int t, vec3 a) {
    return vec3(a.e[0] * t, a.e[1] * t, a.e[2] * t);
}
vec3 operator*(double t, vec3 a) {
    return vec3(a.e[0] * t, a.e[1] * t, a.e[2] * t);
}
vec3 operator*(vec3 a, int t) {
    return t * a; 
}
vec3 operator*(vec3 a, double t) {
    return t * a; 
}
vec3 operator/(vec3 a, int t) {
    return (1.0/t) * a; 
}
vec3 operator/(vec3 a, double t) {
    return (1.0/t) * a; 
}
//do we need x / a as well? idk, we will see ig

double dot(vec3 a, vec3 b) {
    return a.e[0] * b.e[0] + a.e[1] * b.e[1] + a.e[2] * b.e[2];
}
vec3 cross(vec3 a, vec3 b) {
    return vec3(
        a.e[1] * b.e[2] - a.e[2] * b.e[1],
        a.e[2] * b.e[0] - a.e[0] * b.e[2],
        a.e[0] * b.e[1] - a.e[1] * b.e[0]
    );
}

vec3 unit_vector(vec3 a) {
    return a / a.length();
}