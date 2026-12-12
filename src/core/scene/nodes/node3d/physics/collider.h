#pragma once
#include <memory>

#include "box3d/box3d.h"
#include "core/scene/nodes/node3d/node3d.h"
#include "core/scene/nodes/node3d/physics/static_body.h"

namespace scene {
class Collider : public Node3D {
   protected:
    b3ShapeDef shape_def_;

    virtual void on_transform_change() override {}

   public:
    Collider(b3ShapeDef shape_def) : shape_def_(shape_def) {};
    b3ShapeDef shape_def() { return shape_def_; }
};
};  // namespace scene
