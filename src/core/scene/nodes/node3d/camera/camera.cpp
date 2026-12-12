#include "camera.h"

#include "HandmadeMath.h"

void scene::Camera::recompute_view_projection_matrix() {
    HMM_Vec3 world_position = {model_matrix.Columns[3].X, model_matrix.Columns[3].Y,
                               model_matrix.Columns[3].Z};

    HMM_Vec4 forward4 = model_matrix * HMM_Vec4{0.0, 0.0, -1.0, 0.0};
    forward = HMM_Norm(HMM_Vec3{forward4.X, forward4.Y, forward4.Z});

    HMM_Mat4 projection =
        HMM_Perspective_RH_NO(HMM_ToRad(fov), aspect_ratio, near_distance, far_distance);
    HMM_Mat4 view =
        HMM_LookAt_RH(world_position, world_position + forward, HMM_Vec3{0.0, 1.0, 0.0});

    view_projection_matrix = projection * view;
}

void scene::Camera::rotate_yaw(float angle_in_degrees) {
    HMM_Vec3 rotation = transform().get_rotation();
    rotation.Y += angle_in_degrees;
    rotation.Y = std::fmod(rotation.Y, 360.0f);
    if (rotation.Y > 180.0f) rotation.Y -= 360.0f;
    if (rotation.Y < -180.0f) rotation.Y += 360.0f;
    transform().set_rotation(rotation);
}
void scene::Camera::rotate_pitch(float angle_in_degrees) {
    HMM_Vec3 rotation = transform().get_rotation();
    rotation.X = HMM_Clamp(-85.0, rotation.X + angle_in_degrees, 85.0);
    transform().set_rotation(rotation);
}

void scene::Camera::on_transform_change() {
    Node3D::on_transform_change();
    recompute_view_projection_matrix();
}
