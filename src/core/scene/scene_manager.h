#pragma once
#include <memory>

#include "core/events/event.h"
#include "core/events/event_manager.h"
#include "scene.h"

namespace scene {

struct event_change_scene {
    std::shared_ptr<Scene> new_scene;
};

class SceneManager {
   private:
    std::shared_ptr<Scene> current_scene;
    std::shared_ptr<Scene> pending_scene;
    events::EventManager& event_manager_;
    events::subscription_id change_scene_event;

   public:
    explicit SceneManager(std::shared_ptr<Scene> initial, events::EventManager& event_mng)
        : current_scene(std::move(initial)), event_manager_(event_mng) {
        change_scene_event = event_manager_.get<event_change_scene>().subscribe(
            [this](const event_change_scene& payload) { pending_scene = payload.new_scene; });
    }
    ~SceneManager() { event_manager_.get<event_change_scene>().unsubscribe(change_scene_event); }
    SceneManager(const SceneManager&) = delete;
    SceneManager& operator=(const SceneManager&) = delete;

    Scene& current() { return *current_scene; }
    void update() {
        if (pending_scene) {
            current_scene->root()->recursive_cleanup();
            current_scene = std::move(pending_scene);
        }
    }
};

inline std::shared_ptr<SceneManager> create_scene_manager(std::shared_ptr<Scene> initial,
                                                          events::EventManager& event_manager) {
    return std::make_shared<SceneManager>(std::move(initial), event_manager);
}
};  // namespace scene
