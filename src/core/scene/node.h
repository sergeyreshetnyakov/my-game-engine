#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/scene/node_index.h"

namespace scene {

using node_id = uint32_t;  // also defined in node_index.h
class NodeIndex;

class Node : public std::enable_shared_from_this<Node> {
   protected:
    virtual void _on_child_added(Node* child) { on_child_added(child); }
    virtual void _on_parent_changed() { on_parent_changed(); }
    virtual void _init() { init(); }
    virtual void _frame(float delta_time) { frame(delta_time); }
    virtual void _cleanup() { cleanup(); }

   public:
    std::string name = "Node";
    std::weak_ptr<Node> parent;
    std::vector<std::shared_ptr<Node>> children;
    node_id id = 0;

    Node() = default;
    virtual ~Node() = default;

    Node(const Node&) = delete;
    Node& operator=(const Node&) = delete;
    Node(Node&&) = delete;
    Node& operator=(Node&&) = delete;

    explicit Node(std::string name_) : name(std::move(name_)) {}

    bool is_ancestor_of(const Node* node);
    void add_child(std::shared_ptr<Node> child);
    void reparent(std::weak_ptr<Node> new_parent);
    void remove_from_parent();

    template <typename T>
    T* get_child(std::string_view name) {
        for (auto& c : children) {
            if (c->name == name) {
                return dynamic_cast<T*>(c.get());
            }
        }

        return nullptr;
    }

    virtual void on_child_added(Node* child) {}
    virtual void on_parent_changed() {}
    virtual void init() {}
    virtual void frame(float delta_time) {}
    virtual void cleanup() {}

    void recursive_init() {
        _init();
        for (auto& child : children) {
            child->recursive_init();
        }
    }

    void recursive_frame(float delta_time) {
        _frame(delta_time);
        for (auto& child : children) {
            child->recursive_frame(delta_time);
        }
    }

    void recursive_cleanup() {
        _cleanup();
        for (auto& child : children) {
            child->recursive_cleanup();
        }
    }
};

inline std::shared_ptr<Node> create_node(std::string name, NodeIndex& index) {
    std::shared_ptr<Node> ptr = std::make_shared<Node>(name);
    ptr->id = index.add_node(ptr.get());
    return ptr;
}
};  // namespace scene
