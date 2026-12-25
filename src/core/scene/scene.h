#pragma once
#include <memory>

#include "core/physics/physics_world.h"
#include "core/renderer/renderer.h"
#include "core/scene/node_index.h"
#include "core/scene/nodes/node.h"
#include "core/scene/nodes/node3d/camera/camera.h"

namespace scene {

class Scene {
   private:
    std::shared_ptr<renderer::Renderer> renderer_;
    std::shared_ptr<Node> root_;
    std::shared_ptr<Camera> camera_;
    std::unique_ptr<NodeIndex> node_index_;
    std::unique_ptr<physics::World> physics_world_;

   public:
    Scene(std::shared_ptr<Node> root, std::shared_ptr<Camera> camera,
          std::shared_ptr<renderer::Renderer> renderer)
        : root_(std::move(root)),
          camera_(std::move(camera)),
          renderer_(std::move(renderer)),
          node_index_(std::move(create_node_index())),
          physics_world_(physics::create_world()) {}

    const std::shared_ptr<Node>& root() const { return root_; }
    const std::shared_ptr<renderer::Renderer>& renderer() const { return renderer_; }
    const std::shared_ptr<Camera>& camera() const { return camera_; }
    const NodeIndex* node_index() const { return node_index_.get(); }
    physics::World* physics_world() { return physics_world_.get(); }
};

inline std::shared_ptr<Scene> create_scene(std::shared_ptr<Node> root,
                                           std::shared_ptr<Camera> camera,
                                           std::shared_ptr<renderer::Renderer> renderer) {
    return std::make_shared<Scene>(std::move(root), std::move(camera), std::move(renderer));
}
};  // namespace scene
