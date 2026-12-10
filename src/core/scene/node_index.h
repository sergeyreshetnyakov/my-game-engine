#pragma once
#include <cstdint>
#include <memory>
#include <unordered_map>

#include "node.h"

namespace scene {

using node_id = uint32_t;  // also defined in node.h
class Node;

class NodeIndex {
   private:
    std::unordered_map<node_id, Node*> index;
    node_id last_added_id = 0;

   public:
    node_id add_node(Node* node) {
        last_added_id++;
        index.emplace(last_added_id, node);
        return last_added_id;
    }

    template <typename T>
    T* get_node(node_id id) {
        auto it = index.find(id);
        if (it != index.end()) {
            return dynamic_cast<T*>(it->second);
        }
        return nullptr;
    }

    void remove_node(node_id id) {
        auto it = index.find(id);
        if (it != index.end()) {
            it->second->remove_from_parent();
            index.erase(it);
        }
    }
};

inline std::unique_ptr<NodeIndex> create_node_index() { return std::make_unique<NodeIndex>(); }
};  // namespace scene
