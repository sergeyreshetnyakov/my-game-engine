#pragma once
#include <memory>

#include "core/renderer/renderer.h"
#include "core/scene/node.h"
#include "core/scene/node3d/camera/camera.h"

namespace scene {
class Scene {
   private:
    std::shared_ptr<renderer::Renderer> renderer_;
    std::shared_ptr<Node> root_;
    Camera* camera_;

   public:
    Scene(std::shared_ptr<Node> root, Camera* camera, std::shared_ptr<renderer::Renderer> renderer)
        : root_(std::move(root)), renderer_(std::move(renderer)), camera_(camera) {}

    const std::shared_ptr<renderer::Renderer>& renderer() const { return renderer_; }
    const Camera* camera() const { return camera_; }
    const std::shared_ptr<Node>& root() const { return root_; }
};

inline std::shared_ptr<Scene> create_scene(std::shared_ptr<Node> root, Camera* camera,
                                           std::shared_ptr<renderer::Renderer> renderer) {
    return std::make_shared<Scene>(std::move(root), camera, std::move(renderer));
}
};  // namespace scene
