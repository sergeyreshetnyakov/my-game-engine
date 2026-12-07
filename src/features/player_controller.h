#pragma once
#include <memory>

#include "core/events/event.h"
#include "core/events/event_manager.h"
#include "core/events/sokol_events_adapter.h"
#include "core/physics/physics_world.h"
#include "core/scene/node3d/camera/camera.h"
#include "core/scene/node3d/physics/physical_body.h"

class PlayerController : public scene::PhysicalBody {
   private:
    scene::Camera* camera = nullptr;
    events::EventManager& event_manager;
    events::subscription_id key_down_subscription;
    events::subscription_id key_up_subscription;
    events::subscription_id mouse_motion_subscription;

    float pending_yaw = 0.0;
    float pending_pitch = 0.0;

    bool is_w_pressed = false;
    bool is_a_pressed = false;
    bool is_s_pressed = false;
    bool is_d_pressed = false;

    void handle_input_events();

    virtual void on_child_added(Node* child) override;

   public:
    float speed = 2.0;
    float mouse_sensitivity = 0.005;

    PlayerController(events::EventManager& event_manager_,
                     std::shared_ptr<physics::PhysicsWorld> world, float speed_, float mass,
                     float mouse_sensitivity_)
        : scene::PhysicalBody(world, mass),
          event_manager(event_manager_),
          speed(speed_),
          mouse_sensitivity(mouse_sensitivity_) {
        handle_input_events();
    }

    ~PlayerController() {
        event_manager.get<events::event_input_key_down>().unsubscribe(key_down_subscription);
        event_manager.get<events::event_input_key_up>().unsubscribe(key_up_subscription);
        event_manager.get<events::event_input_mouse_motion>().unsubscribe(
            mouse_motion_subscription);
    }

    virtual void frame(float delta_time) override;
};

inline std::shared_ptr<PlayerController> create_player_controller(
    events::EventManager& event_manager, std::shared_ptr<physics::PhysicsWorld> world, float speed,
    float mass, float mouse_sensitivity) {
    return std::make_shared<PlayerController>(event_manager, world, speed, mass, mouse_sensitivity);
}
