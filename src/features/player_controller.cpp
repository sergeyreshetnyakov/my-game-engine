#include "player_controller.h"

#include "HandmadeMath.h"
#include "core/events/sokol_events_adapter.h"
#include "core/scene/node3d/camera/camera.h"

void PlayerController::on_child_added(Node* child) {
    if (auto* camera_ = dynamic_cast<scene::Camera*>(child)) {
        camera = camera_;
    }
}
void PlayerController::handle_input_events() {
    {
        auto& key_down = event_manager.get<events::event_input_key_down>();
        auto& key_up = event_manager.get<events::event_input_key_up>();
        auto& mouse_motion = event_manager.get<events::event_input_mouse_motion>();

        key_down_subscription =
            key_down.subscribe([this](const events::event_input_key_down& payload) {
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
}

void PlayerController::frame(float delta_time) {
    if (!camera) return;

    camera->rotate_pitch(pending_pitch * mouse_sensitivity);
    pending_pitch = 0;
    camera->rotate_yaw(pending_yaw * mouse_sensitivity);
    pending_yaw = 0;

    HMM_Vec3 up = {0.0f, 1.0f, 0.0f};
    HMM_Vec3 forward = camera->get_forward();
    forward.Y = 0.0f;

    if (HMM_LenSqr(forward) > 0.0001f) {
        forward = HMM_Norm(forward);
    } else {
        forward = {0.0f, 0.0f, 0.0f};
    }

    HMM_Vec3 right = {0.0f, 0.0f, 0.0f};
    if (HMM_LenSqr(forward) > 0.0001f) {
        right = HMM_Norm(HMM_Cross(forward, up));
    }

    HMM_Vec3 velocity = {0.0f, 0.0f, 0.0f};

    if (is_w_pressed) velocity += forward;
    if (is_s_pressed) velocity -= forward;
    if (is_d_pressed) velocity += right;
    if (is_a_pressed) velocity -= right;

    if (HMM_LenSqr(velocity) > 0.0001f) {
        velocity = HMM_Norm(velocity) * speed;
    }

    transform().translate(velocity * delta_time);
}
