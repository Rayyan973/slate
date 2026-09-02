#pragma once
#include "vec.h"

struct mat4 {
    float m[4][4];
    mat4();

    static mat4 identity();
    mat4 operator*(const mat4& o) const;
    vec4 operator*(const vec4& v) const; 
};

mat4 perspective(float fov_rad, float aspect, float n, float f);
mat4 lookAt(const vec3& eye, const vec3& target, const vec3& up);
mat4 rotateY(float angle);
mat4 translate(const vec3& t);