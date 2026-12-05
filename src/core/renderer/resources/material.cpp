#include "material.h"

#include <memory>

#include "HandmadeMath.h"
#include "core/renderer/resources/texture.h"

renderer::Material::Material(std::shared_ptr<Texture> _diffuse_texture, HMM_Vec4 _diffuse_color)
    : diffuse_texture(_diffuse_texture), diffuse_color(_diffuse_color) {
    sg_view_desc diffuse_view_desc = {};
    diffuse_view_desc.texture.image = _diffuse_texture->image;
    diffuse = sg_make_view(&diffuse_view_desc);
}

renderer::Material::Material(HMM_Vec4 _diffuse_color) : diffuse_color(_diffuse_color) {
    sg_view_desc diffuse_view_desc = {};
    diffuse_texture = create_white_texture();
    diffuse_view_desc.texture.image = diffuse_texture->image;
    diffuse = sg_make_view(&diffuse_view_desc);
}

renderer::Material::~Material() { sg_destroy_view(diffuse); }
