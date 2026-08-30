#pragma once
#include <vector>
#include <cstdint>
#include <string>

struct FrameBuffer {
    int width, height;

    std::vector<uint8_t> color_buffer;
    std::vector<float> depth_buffer;

    FrameBuffer(int w, int h);

    void clear(uint8_t r, uint8_t g, uint8_t b, float depth=1.0f);
    void setPixel(int x, int y, uint8_t r, uint8_t g, uint8_t b);
    void savePNG(const std::string& filename) const;
};