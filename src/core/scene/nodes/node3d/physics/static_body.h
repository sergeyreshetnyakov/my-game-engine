#pragma once

#include "box3d/box3d.h"
#include "core/physics/helpers.h"
#include "core/physics/physics_world.h"
#include "core/scene/nodes/node3d/node3d.h"
#include "core/scene/nodes/node3d/physics/collider.h"

namespace scene {

class StaticBody : public Node3D {
   protected:
    b3BodyId body_ = b3_nullBodyId;
    physics::World* world_ = nullptr;

    void create_body(b3BodyType type) {
        b3BodyDef body_def = b3DefaultBodyDef();
        body_def.type = type;

        HMM_Vec3 pos = get_global_position();
        HMM_Quat rot = physics::euler_to_quat(get_global_rotation());

        body_def.position = (b3Vec3){pos.X, pos.Y, pos.Z};
        body_def.rotation = (b3Quat){(b3Vec3){rot.X, rot.Y, rot.Z}, rot.W};

        body_ = b3CreateBody(world_->world(), &body_def);
    }

    StaticBody(physics::World* world, b3BodyType type) : world_(world) { create_body(type); }

   public:
    explicit StaticBody(physics::World* world) : world_(world) { create_body(b3_staticBody); }

    ~StaticBody() override {
        if (!B3_IS_NULL(body_)) {
            b3DestroyBody(body_);
            body_ = b3_nullBodyId;
        }
    }

    b3BodyId body_id() const { return body_; }

    void on_child_added(Node* child) override {
        Node3D::on_child_added(child);
        if (auto* collider = dynamic_cast<Collider*>(child)) {
            collider->create_shape(body_);
        }
    }

   protected:
    void on_transform_change() override {
        Node3D::on_transform_change();
        sync_body_from_scene();
    }

    void sync_body_from_scene() {
        if (B3_IS_NULL(body_)) return;

        HMM_Vec3 pos = get_global_position();
        HMM_Quat rot = physics::euler_to_quat(get_global_rotation());

        b3Body_SetTransform(body_, (b3Vec3){pos.X, pos.Y, pos.Z},
                            (b3Quat){(b3Vec3){rot.X, rot.Y, rot.Z}, rot.W});
    }
};

inline std::shared_ptr<StaticBody> create_static_body(physics::World* world) {
    return std::make_shared<StaticBody>(world);
}
}  // namespace scene
