#pragma once
#include "HandmadeMath.h"
#include "core/scene/node_index.h"
#include "core/scene/nodes/node.h"
#include "core/scene/nodes/node3d/transform/transform.h"

namespace scene {
class Node3D : public Node {
   protected:
    Transform local_transform;
    HMM_Mat4 model_matrix = HMM_M4D(1);

    virtual void on_transform_change();
    virtual void _on_child_added(Node* child) override;
    virtual void _on_parent_changed() override {
        on_transform_change();
        Node::on_parent_changed();
    }

   public:
    Node3D() {
        local_transform.set_change_cb([this]() { on_transform_change(); });
    };

    Node3D(std::string name_) : Node(std::move(name_)) {
        local_transform.set_change_cb([this]() { on_transform_change(); });
    }

    const HMM_Mat4& get_model_matrix() const { return model_matrix; }
    HMM_Vec3 get_global_position();
    HMM_Vec3 get_global_rotation();

    Transform& transform() { return local_transform; }
};

inline std::shared_ptr<Node3D> create_node3d(std::string name, NodeIndex& index) {
    std::shared_ptr<Node3D> ptr = std::make_shared<Node3D>(name);
    ptr->id = index.add_node(ptr.get());
    return std::make_shared<Node3D>(name);
}
};  // namespace scene
