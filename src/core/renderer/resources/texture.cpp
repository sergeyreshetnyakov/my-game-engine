#include "texture.h"

#include <stb_image.h>

#include <iostream>
#include <vector>

std::shared_ptr<renderer::Texture> renderer::create_texture_from_file(const char* path) {
    int width, height, channels;
    unsigned char* data = stbi_load(path, &width, &height, &channels, 4);
    if (!data) {
        std::cout << "failed to load image " << path << std::endl
                  << stbi_failure_reason() << std::endl;

        return create_chess_texture();
    }
    sg_image_desc image_desc = {};
    image_desc.type = SG_IMAGETYPE_2D;
    image_desc.width = width;
    image_desc.height = height;
    image_desc.pixel_format = SG_PIXELFORMAT_RGBA8;
    image_desc.data = {
        .ptr = data,
        .size = size_t(width * height * 4),
    };

    sg_image image = sg_make_image(image_desc);

    stbi_image_free(data);
    return std::make_shared<renderer::Texture>(image);
}

sg_image renderer::create_white_image() {
    static const uint8_t white[4] = {255, 255, 255, 255};
    sg_image_desc white_image_desc = {};
    white_image_desc.type = SG_IMAGETYPE_2D;
    white_image_desc.width = 1;
    white_image_desc.height = 1;
    white_image_desc.pixel_format = SG_PIXELFORMAT_RGBA8;
    white_image_desc.data = {.ptr = &white, .size = sizeof(white)};

    sg_image white_texture = sg_make_image(&white_image_desc);

    return white_texture;
}

sg_image renderer::create_chess_image() {
    const int size = 64;
    const int tile_size = 8;
    std::vector<uint8_t> data(size * size * 4);

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            int idx = (y * size + x) * 4;
            int c = ((x / tile_size) + (y / tile_size)) % 2;
            if (c) {
                data[idx] = 255;
                data[idx + 1] = 0;
                data[idx + 2] = 255;
            } else {
                data[idx] = 0;
                data[idx + 1] = 0;
                data[idx + 2] = 0;
            }
            data[idx + 3] = 255;
        }
    }

    sg_image_desc chess_image_desc = {};
    chess_image_desc.type = SG_IMAGETYPE_2D;
    chess_image_desc.width = size;
    chess_image_desc.height = size;
    chess_image_desc.pixel_format = SG_PIXELFORMAT_RGBA8;
    chess_image_desc.data = {.ptr = data.data(), .size = data.size()};

    sg_image chess_texture = sg_make_image(&chess_image_desc);
    return chess_texture;
}
