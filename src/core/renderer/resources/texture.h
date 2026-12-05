#pragma once
#include <sokol_gfx.h>

#include <memory>

namespace renderer {
class Texture {
   public:
    sg_image image;

    explicit Texture(sg_image _image) : image(_image) {};

    ~Texture() { sg_destroy_image(image); };
};

sg_image create_white_image();
sg_image create_chess_image();
inline std::shared_ptr<Texture> create_white_texture() {
    return std::make_shared<Texture>(create_white_image());
}
inline std::shared_ptr<Texture> create_chess_texture() {
    return std::make_shared<Texture>(create_chess_image());
}

std::shared_ptr<Texture> create_texture_from_file(const char* path);
};  // namespace renderer
