#pragma once
#include <cstdint>
#include <memory>
#include <unordered_map>

namespace scene {

using node_id = uint32_t;  // also declared in node.h
class Node;

class NodeIndex {
   private:
    std::unordered_map<node_id, Node*> index;
    node_id last_added_id = 0;

   public:
    node_id add_node(Node* node);
    void remove_node(node_id id);

    template <typename T>
    T* get_node(node_id id) {
        auto it = index.find(id);
        if (it != index.end()) {
            return dynamic_cast<T*>(it->second);
        }
        return nullptr;
    }
};

std::unique_ptr<NodeIndex> create_node_index();
};  // namespace scene
