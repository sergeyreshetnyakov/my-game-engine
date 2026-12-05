#include "node3d.h"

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

void scene::Node3D::on_child_added(Node* child) {
    if (auto* node3d_child = dynamic_cast<Node3D*>(child)) {
        node3d_child->on_transform_change();
    }
}
