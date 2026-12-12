#pragma once
#include <cstdint>
#include <memory>
#include <utility>

#include "core/renderer/meshes/primitives.h"
#include "core/renderer/resources/material.h"
#include "core/scene/node_index.h"
#include "mesh.h"

namespace scene {
class Plane : public Mesh {
   public:
    Plane(std::string name, std::shared_ptr<renderer::Renderer> renderer_,
          std::shared_ptr<renderer::Material> material_, float width, float depth, uint32_t tiles)
        : Mesh(std::move(name), renderer_, renderer::create_plane_mesh(width, depth, tiles),
               material_) {}
};
inline std::shared_ptr<Plane> create_plane(std::string name, NodeIndex& index,
                                           std::shared_ptr<renderer::Renderer> renderer,
                                           std::shared_ptr<renderer::Material> material,
                                           float width, float depth, uint32_t tiles) {
    auto ptr = std::make_shared<Plane>(std::move(name), renderer, material, width, depth, tiles);
    ptr->id = index.add_node(ptr.get());
    return ptr;
}

class Box : public Mesh {
   public:
    Box(std::string name, std::shared_ptr<renderer::Renderer> renderer_,
        std::shared_ptr<renderer::Material> material_, float width, float height, float depth,
        uint32_t tiles)
        : Mesh(std::move(name), renderer_, renderer::create_box_mesh(width, height, depth, tiles),
               material_) {}
};
inline std::shared_ptr<Box> create_box(std::string name, NodeIndex& index,
                                       std::shared_ptr<renderer::Renderer> renderer,
                                       std::shared_ptr<renderer::Material> material, float width,
                                       float height, float depth, uint32_t tiles) {
    auto ptr =
        std::make_shared<Box>(std::move(name), renderer, material, width, height, depth, tiles);
    ptr->id = index.add_node(ptr.get());
    return ptr;
}

class Sphere : public Mesh {
   public:
    Sphere(std::string name, std::shared_ptr<renderer::Renderer> renderer_,
           std::shared_ptr<renderer::Material> material_, float radius, uint32_t slices,
           uint32_t stacks)
        : Mesh(std::move(name), renderer_, renderer::create_sphere_mesh(radius, slices, stacks),
               material_) {}
};
inline std::shared_ptr<Sphere> create_sphere(std::string name, NodeIndex& index,
                                             std::shared_ptr<renderer::Renderer> renderer,
                                             std::shared_ptr<renderer::Material> material,
                                             float radius, uint32_t slices, uint32_t stacks) {
    auto ptr =
        std::make_shared<Sphere>(std::move(name), renderer, material, radius, slices, stacks);
    ptr->id = index.add_node(ptr.get());
    return ptr;
}

class Cylinder : public Mesh {
   public:
    Cylinder(std::string name, std::shared_ptr<renderer::Renderer> renderer_,
             std::shared_ptr<renderer::Material> material_, float radius, float height,
             uint32_t slices, uint32_t stacks)
        : Mesh(std::move(name), renderer_,
               renderer::create_cylinder_mesh(radius, height, slices, stacks), material_) {}
};
inline std::shared_ptr<Cylinder> create_cylinder(std::string name, NodeIndex& index,
                                                 std::shared_ptr<renderer::Renderer> renderer,
                                                 std::shared_ptr<renderer::Material> material,
                                                 float radius, float height, uint32_t slices,
                                                 uint32_t stacks) {
    auto ptr = std::make_shared<Cylinder>(std::move(name), renderer, material, radius, height,
                                          slices, stacks);
    ptr->id = index.add_node(ptr.get());
    return ptr;
}

class Torus : public Mesh {
   public:
    Torus(std::string name, std::shared_ptr<renderer::Renderer> renderer_,
          std::shared_ptr<renderer::Material> material_, float radius, float ring_radius,
          uint16_t sides, uint16_t rings)
        : Mesh(std::move(name), renderer_,
               renderer::create_torus_mesh(radius, ring_radius, sides, rings), material_) {}
};

inline std::shared_ptr<Torus> create_torus(std::string name, NodeIndex& index,
                                           std::shared_ptr<renderer::Renderer> renderer,
                                           std::shared_ptr<renderer::Material> material,
                                           float radius, float ring_radius, uint16_t sides,
                                           uint16_t rings) {
    auto ptr = std::make_shared<Torus>(std::move(name), renderer, material, radius, ring_radius,
                                       sides, rings);
    ptr->id = index.add_node(ptr.get());
    return ptr;
}
};  // namespace scene
