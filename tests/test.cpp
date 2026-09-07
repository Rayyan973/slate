#include "rasterizer.h"
#include <climits>
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>

static void check(bool ok, const char* message) {
    if(!ok) throw std::runtime_error(message);
}

static bool closeTo(float a, float b) {
    return std::abs(a-b)<0.00001f;
}

static void testTransforms() {
    mat4 model = translate({1, 2, 3}) * rotateY(1.5707963f);
    vec4 p = model * vec4(1, 0, 0, 1);
    check(closeTo(p.x, 1) && p.y==2 && closeTo(p.z, 2) && p.w==1, "model order");

    mat4 view = lookAt({3, 0, 0}, {0, 0, 0}, {0, 1, 0});
    p = view * vec4(0, 0, 0, 1);
    check(p.x==0 && p.y==0 && p.z==-3, "camera direction");

    mat4 projection = perspective(1.5707963f, 2, 1, 5);
    vec4 a = projection * vec4(2, 1, -1, 1);
    vec4 b = projection * vec4(0, 0, -5, 1);
    check(closeTo(a.x/a.w, 1) && closeTo(a.y/a.w, 1), "field of view");
    check(closeTo(a.z/a.w, -1) && closeTo(b.z/b.w, 1), "clip planes");
}

static void testFrameBuffer() {
    for(int width : {-1, 0, INT_MAX, INT_MAX/4}) {
        try {
            FrameBuffer bad(width, 3);
        }
        catch(const std::invalid_argument&) {
            continue;
        }
        check(false, "invalid width accepted");
    }

    FrameBuffer fb(3, 2);
    fb.clear(1, 2, 3, 0.75f);
    std::vector<uint8_t> original = fb.color_buffer;
    fb.setPixel(-1, 1, 7, 8, 9);
    fb.setPixel(3, 0, 7, 8, 9);
    fb.setPixel(0, 2, 7, 8, 9);
    check(fb.color_buffer==original, "out of bounds write");

    fb.setPixel(2, 1, 4, 5, 6);
    check(fb.color_buffer[0]==1 && fb.color_buffer[15]==4 && fb.color_buffer[17]==6, "rgb layout");
    check(fb.depth_buffer[5]==0.75f, "clear depth");
}

static void testCoverage() {
    mat4 m = mat4::identity();
    for(int size : {1, 6, 32}) {
        FrameBuffer fb(size, size);
        render_pipeline(fb, m, m, m);

        //the projected square spans the middle half of each axis
        for(int y=0; y<size; y++) {
            for(int x=0; x<size; x++) {
                bool inX = 4*x+2>=size && 4*x+2<3*size;
                bool inY = 4*y+2>=size && 4*y+2<3*size;
                int i = y*size + x;
                bool covered = inX && inY;
                check(fb.depth_buffer[i]==(covered ? 0.75f : 1.0f), "winding or shared edge");
                check(fb.color_buffer[3*i]==(covered ? 49 : 0), "face color");
            }
        }
    }
}

static void testDepth() {
    mat4 m = mat4::identity();
    mat4 far = translate({0, 0, 0.25f});
    mat4 near = translate({0, 0, -0.75f}) * rotateY(3.1415927f);
    FrameBuffer a(16, 16), b(16, 16);

    render_pipeline(a, far, m, m);
    check(closeTo(a.depth_buffer[136], 0.875f), "far depth");
    render_pipeline(a, near, m, m);
    render_pipeline(b, near, m, m);
    render_pipeline(b, far, m, m);
    check(a.color_buffer==b.color_buffer && a.depth_buffer==b.depth_buffer, "draw order");
    check(closeTo(a.depth_buffer[136], 0.375f) && a.color_buffer[408]==110, "nearest face");

    //tilt depth without changing the projected square
    mat4 shear = m;
    shear.m[2][0] = 0.5f;
    a.clear(0, 0, 0);
    render_pipeline(a, shear, m, m);
    for(int x=4; x<12; x++) {
        float ndcX = (x+0.5f)/8 - 1;
        check(closeTo(a.depth_buffer[128+x], 0.75f + ndcX*0.25f), "interpolated depth");
    }
}

static void testClipping() {
    mat4 m = mat4::identity();
    FrameBuffer fb(24, 16);
    std::vector<float> empty = fb.depth_buffer;

    mat4 invalid = m;
    invalid.m[0][0] = std::numeric_limits<float>::infinity();
    render_pipeline(fb, invalid, m, m);
    render_pipeline(fb, mat4(), m, m);
    mat4 flat = m;
    flat.m[1][1] = 0;
    render_pipeline(fb, flat, m, m);
    check(fb.depth_buffer==empty, "invalid or degenerate transform");

    mat4 projection = perspective(1.2f, 1.5f, 0.5f, 5);
    for(float z : {-6.0f, -0.75f, 2.0f}) {
        render_pipeline(fb, translate({0, 0, z}), m, projection);
        check(fb.depth_buffer==empty, "near, far or behind camera");
    }

    mat4 wide = m;
    wide.m[0][0] = 4;
    wide.m[1][1] = 4;
    render_pipeline(fb, wide, m, m);
    for(float depth : fb.depth_buffer) check(depth==0.75f, "viewport clipping");

    fb.clear(0, 0, 0);
    mat4 tilted = translate({0, 0, -1}) * rotateY(0.7f);
    render_pipeline(fb, tilted, m, projection);
    int count = 0;
    for(float depth : fb.depth_buffer) {
        check(depth>=0 && depth<=1, "clipped depth range");
        if(depth<1) count++;
    }
    check(count>0 && count<24*16, "near plane intersection");
}

static void testPerspective() {
    //only the left face is visible after clipping the front
    FrameBuffer fb(32, 32);
    mat4 projection = perspective(1.5707963f, 1, 0.25f, 4);
    mat4 model = translate({0.75f, 0, -0.25f});
    render_pipeline(fb, model, mat4::identity(), projection);

    for(int y=0; y<32; y++) {
        for(int x=0; x<32; x++) {
            //intersect the ray through the pixel with x = 0.25
            float dx = (x-15.5f)/16, dy = (15.5f-y)/16;
            float t = 0.25f/dx;
            float depth = 1;
            if(t>=0.25f && t<=0.75f && std::abs(t*dy)<0.5f) {
                depth = (4.0f/3.75f) * (1 - 0.25f/t);
            }
            check(closeTo(fb.depth_buffer[y*32+x], depth), "perspective ray intersection");
        }
    }
}

int main() {
    try {
        testTransforms();
        testFrameBuffer();
        testCoverage();
        testDepth();
        testClipping();
        testPerspective();
    }
    catch(const std::exception& e) {
        std::cerr<<e.what()<<"\n";
        return 1;
    }

    std::cout<<"6 renderer checks passed\n";
    return 0;
}
