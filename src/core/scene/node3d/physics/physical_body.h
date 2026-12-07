#pragma once
#include <memory>

#include "HandmadeMath.h"
#include "core/physics/helpers.h"
#include "core/physics/physics_world.h"
#include "core/scene/node.h"
#include "core/scene/node3d/node3d.h"
#include "core/scene/node3d/physics/collider.h"
#include "nudge.h"
#include "vmath.h"

namespace scene {
class PhysicalBody : public Node3D {
   private:
    std::shared_ptr<physics::PhysicsWorld> world;
    Body body_;
    bool is_syncing_physics_transform = false;

    virtual void _on_child_added(Node* child) override {
        Node3D::_on_child_added(child);
        if (auto* shape = dynamic_cast<Collider*>(child)) {
            body_add_shape(world->world(), body_, *shape->shape());
        }
        on_child_added(child);
    }

    virtual void on_transform_change() override {
        Node3D::on_transform_change();
        if (!is_syncing_physics_transform) {
            HMM_Vec3 pos = get_global_position();
            HMM_Vec3 rot = get_global_rotation();
            v3 pos_v3 = physics::hmm_vec3_to_v3(pos);
            quat rot_quat = physics::euler_to_quat(rot);

            body_set_position(world->world(), body_, pos_v3);
        }
    }
    virtual void _frame(float delta_time) override {
        is_syncing_physics_transform = true;
        v3 p = body_get_position(world->world(), body_);
        quat r = body_get_rotation(world->world(), body_);
        HMM_Vec3 pos = physics::v3_to_hmm_vec3(p);
        HMM_Vec3 rot = physics::quat_to_euler(r);
        transform().set_position(pos);
        transform().set_rotation(rot);
        is_syncing_physics_transform = false;

        frame(delta_time);
    }

   public:
    PhysicalBody(std::shared_ptr<physics::PhysicsWorld> world_, float mass) : world(world_) {
        HMM_Vec3 pos = transform().get_position();
        BodyParams params = {.position = {.x = pos.X, .y = pos.Y, .z = pos.Z}, .mass = mass};
        body_ = create_body(world->world(), params);
    }

    ~PhysicalBody() {
        if (world) {
            destroy_body(world->world(), body_);
        }
    }

    Body& body() { return *&body_; }

    void set_velocity(HMM_Vec3 velocity) {
        body_set_velocity(world->world(), body_, physics::hmm_vec3_to_v3(velocity));
    }
};

inline std::shared_ptr<PhysicalBody> create_physical_body(
    std::shared_ptr<physics::PhysicsWorld> world, float mass) {
    return std::make_shared<PhysicalBody>(world, mass);
}
};  // namespace scene
