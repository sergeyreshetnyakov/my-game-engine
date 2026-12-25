#pragma once
#include <memory>

#include "box3d/box3d.h"

namespace physics {
class World {
   private:
    b3WorldId physics_world_;

   public:
    World() {
        b3WorldDef def = b3DefaultWorldDef();
        physics_world_ = b3CreateWorld(&def);
    }

    ~World() { b3DestroyWorld(physics_world_); }

    World(const World&) = delete;
    World& operator=(const World&) = delete;

    b3WorldId world() { return physics_world_; }

    void step(float time_step, int sub_step_count = 4) {
        b3World_Step(physics_world_, time_step, sub_step_count);
    }

    void set_gravity(b3Vec3 gravity) { b3World_SetGravity(physics_world_, gravity); }

    b3Vec3 gravity() const { return b3World_GetGravity(physics_world_); }
};

inline std::unique_ptr<World> create_world() { return std::make_unique<World>(); }

}  // namespace physics
