#pragma once

#include "core/scene/nodes/node3d/physics/static_body.h"

namespace scene {
class RigidBody : public StaticBody {
   private:
    bool syncing_from_physics_ = false;

   public:
    explicit RigidBody(physics::World* world) : StaticBody(world, b3_dynamicBody) {}

    void set_linear_velocity(b3Vec3 velocity) { b3Body_SetLinearVelocity(body_, velocity); }

    b3Vec3 linear_velocity() const { return b3Body_GetLinearVelocity(body_); }

    void set_angular_velocity(b3Vec3 velocity) { b3Body_SetAngularVelocity(body_, velocity); }

    b3Vec3 angular_velocity() const { return b3Body_GetAngularVelocity(body_); }

    void apply_force(b3Vec3 force, bool wake = true) {
        b3Body_ApplyForceToCenter(body_, force, wake);
    }

    void apply_impulse(b3Vec3 impulse, bool wake = true) {
        b3Body_ApplyLinearImpulseToCenter(body_, impulse, wake);
    }

    void teleport(b3Vec3 position, b3Quat rotation = (b3Quat){(b3Vec3){0, 0, 0}, 1.0f}) {
        b3Body_SetTransform(body_, position, rotation);
    }

    b3Vec3 position() const { return b3Body_GetPosition(body_); }
    b3Quat rotation() const { return b3Body_GetRotation(body_); }

    void sync_transform_from_physics() {
        if (B3_IS_NULL(body_)) return;

        b3Vec3 p = b3Body_GetPosition(body_);
        b3Quat q = b3Body_GetRotation(body_);

        HMM_Vec3 pos = HMM_V3(p.x, p.y, p.z);

        HMM_Quat rot = HMM_Q(q.v.x, q.v.y, q.v.z, q.s);
        HMM_Vec3 rot_euler = physics::quat_to_euler(rot);

        syncing_from_physics_ = true;
        transform().set_position(pos);
        transform().set_rotation(rot_euler);
        syncing_from_physics_ = false;
    }

   protected:
    void on_transform_change() override {
        if (syncing_from_physics_) {
            Node3D::on_transform_change();
            return;
        }
        StaticBody::on_transform_change();
    }
};

inline std::shared_ptr<RigidBody> create_rigid_body(physics::World* world) {
    return std::make_shared<RigidBody>(world);
}
}  // namespace scene
