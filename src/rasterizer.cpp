#include "rasterizer.h"
#include "mesh.h"
#include <algorithm>
#include <cmath>

//part 1: transform
vec4 model_transform(const vec3& pos, const mat4& model) {
    return model * vec4(pos, 1.0f);
}

//part 2: view transform
vec4 view_transform(const vec4& world_pos, const mat4& view) {
    return view * world_pos;
}

//part 3 : projection transform
vec4 projection_transform(const vec4& view_pos, const mat4& projection) {
    return projection * view_pos;
}

//part 4: perspective divide
vec3 perspective_divide(const vec4& clip_pos)  {
    if(clip_pos.w == 0) return vec3(clip_pos.x, clip_pos.y, clip_pos.z); //avoid division by zero
    float inv_w = 1.0f/clip_pos.w;
    return vec3(clip_pos.x * inv_w, clip_pos.y * inv_w, clip_pos.z * inv_w);
}

//part 5: viewport transform
vec3 viewport_transform(const vec3& ndc_pos, int width, int height) {
    return vec3(
        (ndc_pos.x + 1.0f) * 0.5f * width,
        (1.0f - ndc_pos.y) * 0.5f * height, //flip y-axis
        ndc_pos.z
    );
}

//backface culling