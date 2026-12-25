#pragma once

#include <memory>
#include <string>

#include "core/events/event.h"
#include "core/events/event_manager.h"
#include "core/scene/node_index.h"
#include "core/scene/nodes/node3d/camera/camera.h"
#include "core/scene/nodes/node3d/physics/rigid_body.h"

class PlayerController : public scene::RigidBody {
   private:
    scene::Camera* camera = nullptr;
    events::EventManager& event_manager;
    events::subscription_id key_down_subscription;
    events::subscription_id key_up_subscription;
    events::subscription_id mouse_motion_subscription;

    float pending_yaw = 0.0f;
    float pending_pitch = 0.0f;

    bool is_w_pressed = false;
    bool is_a_pressed = false;
    bool is_s_pressed = false;
    bool is_d_pressed = false;

    void handle_input_events();

   protected:
    void on_child_added(scene::Node* child) override;

   public:
    float speed = 5.0f;
    float mouse_sensitivity = 0.005f;

    PlayerController(std::string name_, physics::World* world, events::EventManager& event_manager_,
                     float speed_, float mouse_sensitivity_)
        : scene::RigidBody(world),
          event_manager(event_manager_),
          speed(speed_),
          mouse_sensitivity(mouse_sensitivity_) {
        name = std::move(name_);
        handle_input_events();
    }

    void frame(float delta_time) override;
};

inline std::shared_ptr<PlayerController> create_player_controller(
    std::string name, physics::World* world, events::EventManager& event_manager, float speed,
    float mouse_sensitivity) {
    return std::make_shared<PlayerController>(std::move(name), world, event_manager, speed,
                                              mouse_sensitivity);
}
