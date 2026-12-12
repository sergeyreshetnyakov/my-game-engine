#include "box3d/box3d.h"
#include "box3d/id.h"
#include "box3d/types.h"
#include "core/physics/physics_world.h"
#include "core/scene/nodes/node3d/node3d.h"

namespace scene {
class StaticBody : public Node3D {
   private:
    b3BodyId body;

   public:
    StaticBody(physics::World* world) {
        b3BodyDef body_def = b3DefaultBodyDef();
        body = b3CreateBody(world->physics_world(), &body_def);
    }
};
}  // namespace scene
