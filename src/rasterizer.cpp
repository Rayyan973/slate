#include "rasterizer.h"
#include "mesh.h"
#include <algorithm>
#include <cmath>
#include <vector>

//part 1: transform
vec4 model_transform(const vec3& pos, const mat4& model) {
    return model * vec4(pos, 1.0f);
}

//part 2: view transform
vec4 view_transform(const vec4& world_pos, const mat4& view) {
    return view * world_pos;
}

//part 3: projection transform
vec4 projection_transform(const vec4& view_pos, const mat4& projection) {
    return projection * view_pos;
}

//part 4: perspective divide
vec3 perspective_divide(const vec4& clip_pos) {
    if(clip_pos.w == 0) return vec3(clip_pos.x, clip_pos.y, clip_pos.z); //avoid division by zero
    return vec3(clip_pos.x/clip_pos.w, clip_pos.y/clip_pos.w, clip_pos.z/clip_pos.w);
}

//part 5: viewport transform
vec3 viewport_transform(const vec3& ndc_pos, int width, int height) {
    return vec3(
        (ndc_pos.x + 1.0f) * 0.5f * width,
        (1.0f - ndc_pos.y) * 0.5f * height, //flip y-axis
        ndc_pos.z
    );
}

//clip before dividing so an edge can cross the camera plane
static double plane_distance(const vec4& v, int plane) {
    double w = v.w;
    switch(plane) {
        case 0: return w + v.x;
        case 1: return w - v.x;
        case 2: return w + v.y;
        case 3: return w - v.y;
        case 4: return w + v.z;
        default: return w - v.z;
    }
}

static void clip_triangle(std::vector<vec4>& polygon) {
    std::vector<vec4> temp;
    for(int plane=0; plane<6 && !polygon.empty(); plane++) {
        temp.clear();
        vec4 a = polygon.back();
        double da = plane_distance(a, plane);

        for(const vec4& b : polygon) {
            double db = plane_distance(b, plane);
            if((da<0 && db>0) || (da>0 && db<0)) {
                //same intersection whichever way we walk along the edge
                temp.emplace_back(
                    (da*b.x - db*a.x)/(da-db),
                    (da*b.y - db*a.y)/(da-db),
                    (da*b.z - db*a.z)/(da-db),
                    (da*b.w - db*a.w)/(da-db)
                );
            }
            if(db>=0) temp.push_back(b);
            a = b;
            da = db;
        }
        polygon.swap(temp);
    }
}

static double edge(const vec3& a, const vec3& b, double x, double y) {
    return (a.y-y)*(b.x-x) - (a.x-x)*(b.y-y);
}

static bool inside(double value, const vec3& a, const vec3& b) {
    if(value!=0) return value>0;
    //only one triangle owns a shared edge
    return b.y>a.y || (a.y==b.y && b.x<a.x);
}

static void draw_triangle(
    FrameBuffer& fb, const vec3& a, const vec3& b, const vec3& c, const uint8_t* color
) {
    //backface culling after flipping the y-axis
    double area = edge(a, b, c.x, c.y);
    if(area<=0) return;

    int left = std::max(0, (int)std::floor(std::min({a.x, b.x, c.x})));
    int right = std::min(fb.width, (int)std::ceil(std::max({a.x, b.x, c.x})));
    int top = std::max(0, (int)std::floor(std::min({a.y, b.y, c.y})));
    int bottom = std::min(fb.height, (int)std::ceil(std::max({a.y, b.y, c.y})));

    for(int y=top; y<bottom; y++) {
        for(int x=left; x<right; x++) {
            double u = edge(b, c, x+0.5, y+0.5);
            double v = edge(c, a, x+0.5, y+0.5);
            double w = edge(a, b, x+0.5, y+0.5);
            if(!inside(u, b, c) || !inside(v, c, a) || !inside(w, a, b)) continue;

            //map ndc depth from [-1, 1] to [0, 1]
            float depth = ((u*a.z + v*b.z + w*c.z)/area + 1.0)*0.5;
            int idx = y*fb.width + x;
            if(depth>=fb.depth_buffer[idx]) continue;

            fb.depth_buffer[idx] = depth;
            fb.setPixel(x, y, color[0], color[1], color[2]);
        }
    }
}

void render_pipeline(FrameBuffer& fb, const mat4& model, const mat4& view, const mat4& projection) {
    //two triangles per face in mesh order
    const uint8_t colors[6][3] = {
        { 49, 180, 173}, {240, 131,  82}, {110, 126, 204},
        { 56, 110, 161}, {255, 213, 133}, {173,  87, 116}
    };

    //transform each shared vertex once
    vec4 clip[8];
    for(int i=0; i<8; i++) {
        vec4 world_pos = model_transform(cube_vertices[i], model);
        vec4 view_pos = view_transform(world_pos, view);
        clip[i] = projection_transform(view_pos, projection);

        const vec4& p = clip[i];
        if(!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z) || !std::isfinite(p.w)) return;
    }

    for(int i=0; i<36; i+=3) {
        std::vector<vec4> polygon = {
            clip[cube_indices[i]], clip[cube_indices[i+1]], clip[cube_indices[i+2]]
        };
        clip_triangle(polygon);
        if(polygon.size()<3) continue;

        std::vector<vec3> screen;
        for(const vec4& p : polygon) {
            if(p.w<=0) continue;
            vec3 ndc = perspective_divide(p);
            screen.push_back(viewport_transform(ndc, fb.width, fb.height));
        }

        //clipping can turn one triangle into several
        for(std::size_t j=2; j<screen.size(); j++) {
            draw_triangle(fb, screen[0], screen[j-1], screen[j], colors[i/6]);
        }
    }
}
