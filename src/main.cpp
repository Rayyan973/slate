#include "rasterizer.h"
#include <exception>
#include <iostream>

int main(int argc, char** argv) {
    if(argc>2) {
        std::cerr<<"usage: "<<argv[0]<<" [output.png]\n";
        return 2;
    }

    try {
        std::string filename = argc==2 ? argv[1] : "cube.png";
        FrameBuffer fb(800, 600);
        fb.clear(21, 29, 44);

        mat4 model = rotateY(-0.6f);
        mat4 view = lookAt({0, 1.4f, 3}, {0, 0, 0}, {0, 1, 0});
        mat4 projection = perspective(0.8f, (float)fb.width/fb.height, 0.1f, 10.0f);

        render_pipeline(fb, model, view, projection);
        fb.savePNG(filename);
        std::cout<<"saved "<<filename<<"\n";
    }
    catch(const std::exception& e) {
        std::cerr<<e.what()<<"\n";
        return 1;
    }

    return 0;
}
