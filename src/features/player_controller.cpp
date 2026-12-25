#include "player_controller.h"

#include "HandmadeMath.h"
#include "core/events/sokol_events_adapter.h"


void PlayerController::on_child_added(scene::Node* child) {
    if (auto* camera_ = dynamic_cast<scene::Camera*>(child)) {
        camera = camera_;
    }
}

void PlayerController::handle_input_events() {
    auto& key_down = event_manager.get<events::event_input_key_down>();
    auto& key_up = event_manager.get<events::event_input_key_up>();
    auto& mouse_motion = event_manager.get<events::event_input_mouse_motion>();

    key_down_subscription = key_down.subscribe([this](const events::event_input_key_down& payload) {
        switch (payload.keycode) {
            case SAPP_KEYCODE_W:
                is_w_pressed = true;
                break;
            case SAPP_KEYCODE_A:
                is_a_pressed = true;
                break;
            case SAPP_KEYCODE_S:
                is_s_pressed = true;
                break;
            case SAPP_KEYCODE_D:
                is_d_pressed = true;
                break;
            default:
                break;
        }
    });

    key_up_subscription = key_up.subscribe([this](const events::event_input_key_up& payload) {
        switch (payload.keycode) {
            case SAPP_KEYCODE_W:
                is_w_pressed = false;
                break;
            case SAPP_KEYCODE_A:
                is_a_pressed = false;
                break;
            case SAPP_KEYCODE_S:
                is_s_pressed = false;
                break;
            case SAPP_KEYCODE_D:
                is_d_pressed = false;
                break;
            default:
                break;
        }
    });

    mouse_motion_subscription =
        mouse_motion.subscribe([this](const events::event_input_mouse_motion& payload) {
            pending_pitch += payload.dy;
            pending_yaw += payload.dx;
        });
}

void PlayerController::frame(float delta_time) {
    if (camera) {
        camera->rotate_pitch(pending_pitch * mouse_sensitivity);
        camera->rotate_yaw(pending_yaw * mouse_sensitivity);
    }
    pending_pitch = 0.0f;
    pending_yaw = 0.0f;

    HMM_Vec3 forward = {0.0f, 0.0f, 0.0f};
    HMM_Vec3 right = {0.0f, 0.0f, 0.0f};

    if (camera) {
        forward = camera->get_forward();
        forward.Y = 0.0f;
        if (HMM_LenSqr(forward) > 0.0001f) {
            forward = HMM_Norm(forward);
        }

        const HMM_Vec3 up = {0.0f, 1.0f, 0.0f};
        if (HMM_LenSqr(forward) > 0.0001f) {
            right = HMM_Norm(HMM_Cross(forward, up));
        }
    }

    HMM_Vec3 desired_velocity = {0.0f, 0.0f, 0.0f};
    if (is_w_pressed) desired_velocity += forward;
    if (is_s_pressed) desired_velocity -= forward;
    if (is_d_pressed) desired_velocity += right;
    if (is_a_pressed) desired_velocity -= right;

    if (HMM_LenSqr(desired_velocity) > 0.0001f) {
        desired_velocity = HMM_Norm(desired_velocity) * speed;
    }

    b3Vec3 current_vel = b3Body_GetLinearVelocity(body_);
    b3Vec3 new_vel = {desired_velocity.X, current_vel.y, desired_velocity.Z};
    b3Body_SetLinearVelocity(body_, new_vel);

    sync_transform_from_physics();
}
