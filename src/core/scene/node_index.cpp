#include "node_index.h"

#include "core/scene/nodes/node.h"

scene::node_id scene::NodeIndex::add_node(scene::Node* node) {
    last_added_id++;
    index.emplace(last_added_id, node);
    return last_added_id;
}

void scene::NodeIndex::remove_node(scene::node_id id) {
    auto it = index.find(id);
    if (it != index.end()) {
        it->second->remove_from_parent();
        index.erase(it);
    }
}

std::unique_ptr<scene::NodeIndex> scene::create_node_index() {
    return std::make_unique<scene::NodeIndex>();
}
