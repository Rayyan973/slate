#pragma once
#include "vec.h"
#include "framebuffer.h"
#include "mat4.h"

void render_pipeline(FrameBuffer& fb, const mat4& model, const mat4& view, const mat4& projection);