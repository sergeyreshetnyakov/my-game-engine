#pragma once
#include <memory>

#include "HandmadeMath.h"
#include "core/scene/node_index.h"
#include "core/scene/nodes/node3d/node3d.h"

namespace scene {
class Camera : public Node3D {
   private:
    void recompute_view_projection_matrix();
    float aspect_ratio;
    float fov = 75.0;
    float near_distance = 0.1;
    float far_distance = 100.0;

   protected:
    HMM_Vec3 forward{0.0, 0.0, -1.0};
    HMM_Mat4 view_projection_matrix = HMM_M4D(1);
    virtual void on_transform_change() override;

   public:
    Camera(std::string name, float aspect_ratio_)
        : Node3D(std::move(name)), aspect_ratio(aspect_ratio_) {}
    Camera(std::string name, float aspect_ratio_, float fov_, float near_distance_,
           float far_distance_)
        : Node3D(std::move(name)),
          aspect_ratio(aspect_ratio_),
          fov(fov_),
          near_distance(near_distance_),
          far_distance(far_distance_) {
        recompute_view_projection_matrix();
    }

    void rotate_yaw(float angle_in_degrees);
    void rotate_pitch(float angle_in_degrees);

    HMM_Vec3 get_forward() const { return forward; }
    const HMM_Mat4& get_view_projection_matrix() const { return view_projection_matrix; }

    float get_aspect_ratio() { return aspect_ratio; }
    void set_aspect_ratio(float aspect_ratio_) {
        aspect_ratio = aspect_ratio_;
        recompute_view_projection_matrix();
    }

    float get_fov() { return fov; }
    void set_fov(float fov_) {
        fov = fov_;
        recompute_view_projection_matrix();
    }

    float get_near_distance() { return near_distance; }
    void set_near_distance(float near_distance_) {
        near_distance = near_distance_;
        recompute_view_projection_matrix();
    }

    float get_far_distance() { return far_distance; }
    void set_far_distance(float far_distance_) {
        far_distance = far_distance_;
        recompute_view_projection_matrix();
    }
};
inline std::shared_ptr<Camera> create_camera(std::string name, NodeIndex& index,
                                             float aspect_ratio) {
    std::shared_ptr<Camera> ptr = std::make_shared<Camera>(name, aspect_ratio);
    ptr->id = index.add_node(ptr.get());
    return ptr;
}
inline std::shared_ptr<Camera> create_camera(std::string name, NodeIndex& index, float aspect_ratio,
                                             float fov, float near_distance, float far_distance) {
    std::shared_ptr<Camera> ptr =
        std::make_shared<Camera>(name, aspect_ratio, fov, near_distance, far_distance);
    ptr->id = index.add_node(ptr.get());
    return ptr;
}
};  // namespace scene
