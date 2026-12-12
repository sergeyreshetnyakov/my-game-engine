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

    const b3WorldId physics_world() const { return physics_world_; }

    ~World() { b3DestroyWorld(physics_world_); }
};

inline std::unique_ptr<World> create_world() { return std::make_unique<World>(); }
};  // namespace physics
