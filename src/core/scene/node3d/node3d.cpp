#include "node3d.h"

#include "HandmadeMath.h"

void scene::Node3D::on_transform_change() {
    HMM_Mat4 parent_model = HMM_M4D(1);
    for (auto p = parent.lock(); p; p = p->parent.lock()) {
        if (auto* p3d = dynamic_cast<Node3D*>(p.get())) {
            parent_model = p3d->model_matrix;
            break;
        }
    }
    model_matrix = parent_model * local_transform.get_model_matrix();
    for (auto& c : children)
        if (auto* c3d = dynamic_cast<Node3D*>(c.get())) c3d->on_transform_change();
}

void scene::Node3D::_on_child_added(Node* child) {
    if (auto* node3d_child = dynamic_cast<Node3D*>(child)) {
        node3d_child->on_transform_change();
    }
    on_child_added(child);
}

HMM_Vec3 scene::Node3D::get_global_position() {
    HMM_Vec3 pos = {
        .X = model_matrix.Columns[3].X,
        .Y = model_matrix.Columns[3].Y,
        .Z = model_matrix.Columns[3].Z,
    };

    return pos;
}

HMM_Vec3 scene::Node3D::get_global_rotation() {
    float pitch_rad = asinf(HMM_Clamp(-1.0f, -model_matrix.Columns[2].Y, 1.0f));
    float yaw_rad = atan2f(model_matrix.Columns[2].X, model_matrix.Columns[2].Z);
    float roll_rad = atan2f(model_matrix.Columns[0].Y, model_matrix.Columns[1].Y);

    HMM_Vec3 euler_degrees = {pitch_rad * HMM_RadToDeg, yaw_rad * HMM_RadToDeg,
                              roll_rad * HMM_RadToDeg};
    return euler_degrees;
}
