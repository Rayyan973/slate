#include "framebuffer.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include <algorithm>

FrameBuffer::FrameBuffer(int w, int h): width(w), height(h) {
    color_buffer.resize(w * h * 3, 0);
    depth_buffer.resize(w * h, 1.0f);
}

void FrameBuffer::clear(uint8_t r, uint8_t g, uint8_t b, float depth) {
    for(size_t i=0; i < width*height; i++) {
        color_buffer[i*3 + 0] = r;
        color_buffer[i*3 + 1] = g;
        color_buffer[i*3 + 2] = b;
        depth_buffer[i] = depth;
    }
}

void FrameBuffer::setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b) {
    if(x>=0 && x<width && y>=0 && y<height) {
        int idx = (y*width + x) * 3;

        color_buffer[idx + 0] = r;
        color_buffer[idx + 1] = g;
        color_buffer[idx + 2] = b;
    }
}

void FrameBuffer::savePNG(const std::string& filename) const {
    stbi_write_png(filename.c_str(), width, height, 3, color_buffer.data(), width*3);
}