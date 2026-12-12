#pragma once
#include <sokol_gfx.h>

#include <memory>

#include "HandmadeMath.h"
#include "core/renderer/resources/texture.h"

namespace renderer {
class Material {
   private:
    std::shared_ptr<Texture> diffuse_texture;

   public:
    sg_view diffuse;
    HMM_Vec4 diffuse_color;
    Material(std::shared_ptr<Texture> _diffuse_texture, HMM_Vec4 _diffuse_color);
    Material(HMM_Vec4 _diffuse_color);
    ~Material();
};

inline std::shared_ptr<Material> create_material(std::shared_ptr<Texture> diffuse_texture,
                                                 HMM_Vec4 diffuse_color) {
    return std::make_shared<Material>(diffuse_texture, diffuse_color);
}

inline std::shared_ptr<Material> create_material(HMM_Vec4 diffuse_color) {
    return std::make_shared<Material>(diffuse_color);
}
};  // namespace renderer
