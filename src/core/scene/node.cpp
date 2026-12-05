#include "node.h"

#include <algorithm>
#include <memory>

bool scene::Node::is_ancestor_of(const Node* node) {
    if (!node) return false;
    auto p = node->parent.lock();
    while (p) {
        if (p.get() == this) return true;
        p = p->parent.lock();
    }
    return false;
}

void scene::Node::add_child(std::shared_ptr<Node> child) {
    if (!child || child.get() == this) return;
    if (child->is_ancestor_of(this)) return;
    child->parent = shared_from_this();
    children.push_back(child);
    on_child_added(child.get());
}

scene::Node* scene::Node::get_child(std::string name) {
    for (auto& c : children) {
        if (c->name == name) {
            return c.get();
        }
    }
    return nullptr;
}

void scene::Node::remove_from_parent() {
    if (auto old_parent = this->parent.lock()) {
        auto it = std::find_if(
            old_parent->children.begin(), old_parent->children.end(),
            [this](const std::shared_ptr<Node>& child) { return child.get() == this; });
        if (it != old_parent->children.end()) {
            old_parent->children.erase(it);
        }
        parent.reset();
        on_parent_changed();
    }
}

void scene::Node::reparent(std::weak_ptr<Node> new_parent) {
    auto p = new_parent.lock();
    if (!p) return;
    auto self = shared_from_this();
    self->remove_from_parent();
    p->add_child(self);
}
