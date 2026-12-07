#pragma once
#include <memory>

#include "nudge.h"

namespace physics {
class PhysicsWorld {
   private:
    World world_;

   public:
    PhysicsWorld(float gravity) {
        WorldParams params = {};
        params.gravity.y = -gravity;
        world_ = create_world(params);
    }
    PhysicsWorld(const PhysicsWorld&) = delete;
    PhysicsWorld& operator=(const PhysicsWorld&) = delete;

    ~PhysicsWorld() { destroy_world(world_); }
    World world() { return world_; }

    void process_physics(float delta_time) { world_step(world_, delta_time); }
};

inline std::shared_ptr<PhysicsWorld> create_physics_world(float gravity) {
    return std::make_shared<PhysicsWorld>(gravity);
}
};  // namespace physics
