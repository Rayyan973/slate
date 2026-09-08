#include "framebuffer.h"
#include <climits>
#include <fstream>
#include <stdexcept>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

FrameBuffer::FrameBuffer(int w, int h) : width(w), height(h) {
    //stb uses signed ints for row filter scores and compressed buffer sizes
    if(w<=0 || h<=0 || w>INT_MAX/(3*128) || w>INT_MAX/8/h) {
        throw std::invalid_argument("invalid framebuffer dimensions");
    }

    color_buffer.resize(w * h * 3, 0);
    depth_buffer.resize(w * h, 1.0f);
}

void FrameBuffer::clear(uint8_t r, uint8_t g, uint8_t b, float depth) {
    for(std::size_t i=0; i<depth_buffer.size(); i++) {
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

static void writePNG(void* context, void* data, int size) {
    std::ofstream& file = *static_cast<std::ofstream*>(context);
    file.write(static_cast<const char*>(data), size);
}

void FrameBuffer::savePNG(const std::string& filename) const {
    std::ofstream file(filename, std::ios::binary);
    if(!file) throw std::runtime_error("cannot open " + filename);

    int ok = stbi_write_png_to_func(writePNG, &file, width, height, 3, color_buffer.data(), width*3);
    file.close();
    if(!ok || !file) throw std::runtime_error("cannot write " + filename);
}
