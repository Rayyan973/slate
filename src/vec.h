#pragma once
#include <cmath>

struct vec3 {
    float x, y, z;
    vec3() : x(0), y(0), z(0) {}
    vec3(float x, float y, float z) : x(x), y(y), z(z) {}

    vec3 operator-(const vec3& o) const { return vec3(x-o.x, y-o.y, z-o.z); }
    vec3 operator+(const vec3& o) const { return vec3(x+o.x, y+o.y, z+o.z); }
    vec3 operator*(float s) const { return vec3(x*s, y*s, z*s); }
};

inline float dot(const vec3& a, const vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline vec3 cross(const vec3& a, const vec3& b) {
    return vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

inline vec3 normalize(const vec3& v) {
    float len = std::sqrt(dot(v, v));
    if(len>0) return v * (1.0f / len);
    return v;
}

struct vec4 {
    float x, y, z, w;
    vec4() : x(0), y(0), z(0), w(0) {}
    vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    vec4(const vec3& v, float w) : x(v.x), y(v.y), z(v.z), w(w) {}
};