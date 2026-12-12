#include "transform.h"

#include "HandmadeMath.h"

void scene::Transform::recompute_model_matrix() {
    model_matrix = HMM_Translate(position);
    model_matrix = model_matrix * HMM_Rotate_RH(HMM_ToRad(rotation.Y), HMM_Vec3{0.0, 1.0, 0.0});
    model_matrix = model_matrix * HMM_Rotate_RH(HMM_ToRad(rotation.X), HMM_Vec3{1.0, 0.0, 0.0});
    model_matrix = model_matrix * HMM_Rotate_RH(HMM_ToRad(rotation.Z), HMM_Vec3{0.0, 0.0, 1.0});
    model_matrix = model_matrix * HMM_Scale(scale);
    notify();
}

void scene::Transform::set_position(HMM_Vec3 pos) {
    position = pos;
    recompute_model_matrix();
}

void scene::Transform::translate(HMM_Vec3 trans) {
    position += trans;
    recompute_model_matrix();
}

void scene::Transform::set_rotation(HMM_Vec3 rot) {
    rotation = rot;
    recompute_model_matrix();
}

void scene::Transform::set_scale(HMM_Vec3 scl) {
    scale = scl;
    recompute_model_matrix();
}

void scene::Transform::rotate_x(float angle_in_degrees) {
    rotation.X += angle_in_degrees;
    recompute_model_matrix();
}

void scene::Transform::rotate_y(float angle_in_degrees) {
    rotation.Y += angle_in_degrees;
    recompute_model_matrix();
}

void scene::Transform::rotate_z(float angle_in_degrees) {
    rotation.Z += angle_in_degrees;
    recompute_model_matrix();
}
