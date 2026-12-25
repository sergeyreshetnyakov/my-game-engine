#pragma once

#include "box3d/box3d.h"
#include "core/scene/nodes/node3d/node3d.h"

namespace scene {
class Collider : public Node3D {
   protected:
    b3ShapeDef shape_def_;

    explicit Collider(b3ShapeDef shape_def) : shape_def_(std::move(shape_def)) {}

   public:
    ~Collider() override = default;

    b3ShapeDef shape_def() const { return shape_def_; }

    virtual b3ShapeId create_shape(b3BodyId body_id) = 0;
};

class BoxCollider : public Collider {
   private:
    b3BoxHull hull_;

   public:
    BoxCollider(float hx, float hy, float hz)
        : Collider(b3DefaultShapeDef()), hull_(b3MakeBoxHull(hx, hy, hz)) {}

    b3ShapeId create_shape(b3BodyId body_id) override {
        return b3CreateHullShape(body_id, &shape_def_, &hull_.base);
    }
};

class SphereCollider : public Collider {
   private:
    b3Sphere sphere_;

   public:
    explicit SphereCollider(float radius) : Collider(b3DefaultShapeDef()) {
        sphere_.center = (b3Vec3){0.0f, 0.0f, 0.0f};
        sphere_.radius = radius;
    }

    b3ShapeId create_shape(b3BodyId body_id) override {
        return b3CreateSphereShape(body_id, &shape_def_, &sphere_);
    }
};

class CapsuleCollider : public Collider {
   private:
    b3Capsule capsule_;

   public:
    CapsuleCollider(float radius, float half_height) : Collider(b3DefaultShapeDef()) {
        capsule_.center1 = (b3Vec3){0.0f, -half_height, 0.0f};
        capsule_.center2 = (b3Vec3){0.0f, half_height, 0.0f};
        capsule_.radius = radius;
    }

    b3ShapeId create_shape(b3BodyId body_id) override {
        return b3CreateCapsuleShape(body_id, &shape_def_, &capsule_);
    }
};

inline std::shared_ptr<BoxCollider> create_box_collider(float hx, float hy, float hz) {
    return std::make_shared<BoxCollider>(hx, hy, hz);
}

inline std::shared_ptr<SphereCollider> create_sphere_collider(float radius) {
    return std::make_shared<SphereCollider>(radius);
}

inline std::shared_ptr<CapsuleCollider> create_capsule_collider(float radius, float half_height) {
    return std::make_shared<CapsuleCollider>(radius, half_height);
}
}  // namespace scene
