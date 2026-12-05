#pragma once

#include <memory>

#include "core/renderer/resources/mesh.h"

namespace renderer {
std::shared_ptr<Mesh> create_plane_mesh(float width, float depth, uint32_t tiles);
std::shared_ptr<Mesh> create_box_mesh(float width, float height, float depth, uint32_t tiles);
std::shared_ptr<Mesh> create_sphere_mesh(float radius, uint32_t slices, uint32_t stacks);
std::shared_ptr<Mesh> create_cylinder_mesh(float radius, float height, uint32_t slices,
                                           uint32_t stacks);
std::shared_ptr<Mesh> create_torus_mesh(float radius, float ring_radius, uint16_t sides,
                                        uint16_t rings);
};  // namespace renderer
