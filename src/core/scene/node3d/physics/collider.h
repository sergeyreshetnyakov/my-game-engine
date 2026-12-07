#pragma once

#include <memory>

#include "HandmadeMath.h"
#include "core/physics/helpers.h"
#include "core/scene/node3d/node3d.h"
#include "nudge.h"
#include "vmath.h"

namespace scene {
class Collider : public Node3D {
   protected:
    ShapeParams shape_;

    void apply_transform_to_shape_params() {
        HMM_Vec3 pos = transform().get_position();
        shape_.local_pos = {
            .x = pos.X,
            .y = pos.Y,
            .z = pos.Z,
        };
        HMM_Vec3 rot = transform().get_rotation();
        quat rot_in_quat = physics::euler_to_quat(rot);
        shape_.local_rot = rot_in_quat;
    }

    virtual void on_transform_change() override {
        Node3D::on_transform_change();
        apply_transform_to_shape_params();
    }

   public:
    Collider() = default;
    Collider(ShapeParams params) : shape_(params) { apply_transform_to_shape_params(); }
    ShapeParams* shape() { return &shape_; }
};

class BoxCollider : public Collider {
   public:
    BoxCollider(float width, float height, float depth) {
        shape_ = {
            .type = SHAPE_BOX,
            .box = {.half_extents = {.x = width / 2.0f, .y = height / 2.0f, .z = depth / 2.0f}},
        };
        apply_transform_to_shape_params();
    }
};
inline std::shared_ptr<BoxCollider> create_box_collider(float width, float height, float depth) {
    return std::make_shared<BoxCollider>(width, height, depth);
}

class CapsuleCollider : public Collider {
   public:
    CapsuleCollider(float radius, float half_height) {
        shape_ = {.type = SHAPE_CAPSULE,
                  .capsule = {
                      .half_height = half_height,
                      .radius = radius,
                  }};
        apply_transform_to_shape_params();
    }
};
inline std::shared_ptr<CapsuleCollider> create_capsule_collider(float radius, float half_height) {
    return std::make_shared<CapsuleCollider>(radius, half_height);
}

class SphereCollider : public Collider {
   public:
    SphereCollider(float radius) {
        shape_ = {.type = SHAPE_SPHERE,
                  .sphere = {
                      .radius = radius,
                  }};
        apply_transform_to_shape_params();
    }
};
inline std::shared_ptr<SphereCollider> create_sphere_collider(float radius) {
    return std::make_shared<SphereCollider>(radius);
}
};  // namespace scene
