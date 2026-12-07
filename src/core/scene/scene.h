#pragma once
#include <memory>

#include "core/physics/physics_world.h"
#include "core/renderer/renderer.h"
#include "core/scene/node.h"
#include "core/scene/node3d/camera/camera.h"

namespace scene {
class Scene {
   private:
    std::shared_ptr<renderer::Renderer> renderer_;
    std::shared_ptr<physics::PhysicsWorld> physics_world_;
    std::shared_ptr<Node> root_;
    std::shared_ptr<Camera> camera_;

   public:
    Scene(std::shared_ptr<Node> root, std::shared_ptr<Camera> camera, std::shared_ptr<renderer::Renderer> renderer,
          std::shared_ptr<physics::PhysicsWorld> physics_world)
        : root_(std::move(root)),
          camera_(std::move(camera)),
          renderer_(std::move(renderer)),
          physics_world_(std::move(physics_world)) {}

    const std::shared_ptr<Node>& root() const { return root_; }
    const std::shared_ptr<physics::PhysicsWorld>& physics_world() const { return physics_world_; }
    const std::shared_ptr<renderer::Renderer>& renderer() const { return renderer_; }
    const std::shared_ptr<Camera>& camera() const { return camera_; }
};

inline std::shared_ptr<Scene> create_scene(std::shared_ptr<Node> root, std::shared_ptr<Camera> camera,
                                           std::shared_ptr<renderer::Renderer> renderer,
                                           std::shared_ptr<physics::PhysicsWorld> physics_world) {
    return std::make_shared<Scene>(std::move(root), std::move(camera), std::move(renderer),
                                   std::move(physics_world));
}
};  // namespace scene
