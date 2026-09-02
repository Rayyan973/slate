#pragma once
#include "vec.h"

const vec3 cube_vertices[8] = {
    {-0.5f, -0.5f,  0.5f},
    { 0.5f, -0.5f,  0.5f},
    { 0.5f,  0.5f,  0.5f},
    {-0.5f,  0.5f,  0.5f},
    {-0.5f, -0.5f, -0.5f},
    { 0.5f, -0.5f, -0.5f},
    { 0.5f,  0.5f, -0.5f},
    {-0.5f,  0.5f, -0.5f}
};

const int cube_indices[36] = {
    0, 1, 2, 2, 3, 0, //front
    1, 5, 6, 6, 2, 1, //right
    5, 4, 7, 7, 6, 5, //back
    4, 0, 3, 3, 7, 4, //left
    3, 2, 6, 6, 7, 3, //top
    4, 5, 1, 1, 0, 4 //bottom
};