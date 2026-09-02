#include "mat4.h"
#include <cstring>
#include <cmath>

mat4::mat4() {
    std::memset(m, 0, sizeof(m));
}

mat4 mat4::identity() {
    mat4 r;
    r.m[0][0] = 1;
    r.m[1][1] = 1;
    r.m[2][2] = 1;
    r.m[3][3] = 1;
    return r;
}

mat4 mat4::operator*(const mat4& o) const {
    mat4 r;

    //naive brute force matmul
    for(int i=0; i<4; i++) {
        for(int j=0; j<4; j++) {
            r.m[i][j] = (
                m[i][0] * o.m[0][j] + 
                m[i][1] * o.m[1][j] + 
                m[i][2] * o.m[2][j] + 
                m[i][3] * o.m[3][j]
            );
        }
    }

    return r;
}

vec4 mat4::operator*(const vec4& v) const {
    return vec4(
        m[0][0]*v.x + m[0][1]*v.y + m[0][2]*v.z + m[0][3]*v.w,
        m[1][0]*v.x + m[1][1]*v.y + m[1][2]*v.z + m[1][3]*v.w,
        m[2][0]*v.x + m[2][1]*v.y + m[2][2]*v.z + m[2][3]*v.w,
        m[3][0]*v.x + m[3][1]*v.y + m[3][2]*v.z + m[3][3]*v.w
    );
}

mat4 perspective(float fov_rad, float aspect, float n, float f) {
    mat4 r;
    float tanHalfFov = std::tan(fov_rad/2.0f);

    r.m[0][0] = 1.0f/(aspect*tanHalfFov);
    r.m[1][1] = 1.0f/tanHalfFov;
    r.m[2][2] = -(f+n)/(f-n);
    r.m[2][3] = -(2*f*n)/(f-n);
    r.m[3][2] = -1.0f;

    return r;
}

mat4 lookAt(const vec3& eye, const vec3& target, const vec3& up) {
    vec3 f = normalize(target-eye);
    vec3 r = normalize(cross(f, up));
    vec3 u = cross(r, f);

    mat4 ans = mat4::identity();
    ans.m[0][0] = r.x;
    ans.m[0][1] = r.y;
    ans.m[0][2] = r.z;
    ans.m[0][3] = -dot(r, eye);

    ans.m[1][0] = u.x;
    ans.m[1][1] = u.y;
    ans.m[1][2] = u.z;
    ans.m[1][3] = -dot(u, eye);

    ans.m[2][0] = -f.x;
    ans.m[2][1] = -f.y;
    ans.m[2][2] = -f.z;
    ans.m[2][3] = dot(f, eye);

    return ans;
}

mat4 rotateY(float angle) {
    mat4 r = mat4::identity();
    float c = std::cos(angle);
    float s = std::sin(angle);

    r.m[0][0] = c;
    r.m[0][2] = s;
    r.m[2][0] = -s;
    r.m[2][2] = c;

    return r;
}

mat4 translate(const vec3& t) {
    mat4 r = mat4::identity();

    r.m[0][3] = t.x;
    r.m[1][3] = t.y;
    r.m[2][3] = t.z;

    return r;
}