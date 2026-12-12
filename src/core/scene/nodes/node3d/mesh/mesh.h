#pragma once
#include <memory>

#include "core/renderer/renderer.h"
#include "core/renderer/resources/material.h"
#include "core/renderer/resources/mesh.h"
#include "core/scene/node_index.h"
#include "core/scene/nodes/node3d/node3d.h"


namespace scene {
class Mesh : public Node3D {
   protected:
    std::shared_ptr<renderer::Renderer> renderer;
    std::shared_ptr<renderer::Mesh> mesh;
    std::shared_ptr<renderer::Material> material;
    virtual void _frame(float delta_time) override {
        renderer::Instance instance{
            .mesh = mesh.get(), .material = material.get(), .model_matrix = model_matrix};
        renderer->push_instance_to_queue(instance);
        frame(delta_time);
    }

   public:
    Mesh() = default;
    Mesh(std::string name, std::shared_ptr<renderer::Renderer> renderer_,
         std::shared_ptr<renderer::Mesh> mesh_, std::shared_ptr<renderer::Material> material_)
        : Node3D(std::move(name)), renderer(renderer_), mesh(mesh_), material(material_) {}

    std::shared_ptr<renderer::Material> get_material() { return material; }
    void set_material(std::shared_ptr<renderer::Material> new_material) { material = new_material; }
};

inline std::shared_ptr<Mesh> create_mesh(std::string name, NodeIndex& index,
                                         std::shared_ptr<renderer::Renderer> renderer_,
                                         std::shared_ptr<renderer::Mesh> mesh_,
                                         std::shared_ptr<renderer::Material> material_) {
    std::shared_ptr<Mesh> ptr = std::make_shared<Mesh>(name, renderer_, mesh_, material_);
    ptr->id = index.add_node(ptr.get());
    return ptr;
}
};  // namespace scene
