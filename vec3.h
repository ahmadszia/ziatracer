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
    vec3 operator-() const { return vec3(-e[0], -e[1], -e[2]); }
    // double operator[](int i) const { return e[i]; }
    const double& operator[](int i) const { return e[i]; }
    double& operator[](int i) { return e[i]; }


    //incrementing opeator (should be by refrence)
    //we take it as a const reference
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


    static vec3 random() {
        return vec3(random_double(), random_double(), random_double());
    }
    static vec3 random(double min, double max) {
        vec3 v;
        for (int i = 0; i < 3; i++) v.e[i] = random_double(min, max);
        return v;
    }
    static inline bool near_zero(vec3 a) {
        auto s = 1e-8;
        for (int i = 0; i < 3; i++) {
            if (std::fabs(a.e[i]) > s) return false;
        }
        return true;
    }
};

using point3 = vec3;

//overloading the << operator so that whenever I use cout << v, it outputs the vector
inline std::ostream& operator<<(std::ostream& out, const vec3& v) {
    return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
}

//overloadin the + operator
inline vec3 operator+(const vec3& a, const vec3& b) {
    return vec3(a.x() + b.x(), a.y() + b.y(), a.z() + b.z()); 
}
inline vec3 operator-(const vec3& a, const vec3& b) {
    return vec3(a.x() - b.x(), a.y() - b.y(), a.z() - b.z()); 
}
inline vec3 operator*(const vec3& a, const vec3& b) {
    return vec3(a.e[0] * b.e[0], a.e[1] * b.e[1], a.e[2] * b.e[2]);
}
inline vec3 operator*(double t, const vec3& v) {
    return vec3(v.e[0] * t, v.e[1] * t, v.e[2] * t);
}
inline vec3 operator*(const vec3& v, double t) {
    return t * v;
}
inline vec3 operator/(const vec3& v, double t) {
    return (1.0 / t) * v;
}
//do we need x / a as well? idk, we will see ig

inline double dot(const vec3& a, const vec3& b) {
    return a.e[0] * b.e[0] + a.e[1] * b.e[1] + a.e[2] * b.e[2];
}
inline vec3 cross(const vec3& a, const vec3& b) {
    return vec3(
        a.e[1] * b.e[2] - a.e[2] * b.e[1],
        a.e[2] * b.e[0] - a.e[0] * b.e[2],
        a.e[0] * b.e[1] - a.e[1] * b.e[0]
    );
}

inline vec3 unit_vector(const vec3& a) {
    return a / a.length();
}


inline vec3 random_unit_vector() {
    //turns out in order to generate a trusly random unit vector,
    //one must do them in a sphere and ignore everything outside
    //to prevent over representation of certain vectors


    //aand we also reject stuff around the center 1e-160
    //cuz squaring it overflows to zero so messes it up
    while (true) {
        vec3 x = vec3::random(-1, 1);
        double len = x.length_squared();
        if (len > 1e-160 && len <= 1) {
            return unit_vector(x);
        }
    }
}

inline vec3 random_on_hemisphere(const vec3& normal) {
    vec3 on_unit_sphere = random_unit_vector();
    if (dot(on_unit_sphere, normal) >= 0) return on_unit_sphere;
    else return -on_unit_sphere;
}

inline vec3 reflect(const vec3& v, const vec3& n) {
    return v - 2 * dot(v, n) * n;
}

inline vec3 refract(const vec3& uv, const vec3& n, double eta) {
    double cos = std::fmin(dot(-uv, n), 1.0); 
    vec3 r_perpendicular = eta * (uv + cos * n);
    vec3 r_parallel = -std::sqrt(std::fabs(1.0 - r_perpendicular.length_squared())) * n;
    return r_perpendicular + r_parallel;
}

inline vec3 random_in_unit_disk() {
    while (true) {
        auto p = vec3(random_double(-1, 1), random_double(-1, 1), 0);
        if (p.length_squared() < 1) return p;
    }
}