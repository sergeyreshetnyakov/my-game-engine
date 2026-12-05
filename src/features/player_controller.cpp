#include "player_controller.h"

#include "HandmadeMath.h"
#include "core/events/sokol_events_adapter.h"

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
    HMM_Vec3 up = {0.0, 1.0, 0.0};
    auto forward = camera->get_forward();
    auto right = HMM_Cross(up, forward);

    if (is_w_pressed) transform().translate(forward * speed * delta_time);
    if (is_s_pressed) transform().translate(-forward * speed * delta_time);
    if (is_d_pressed) transform().translate(right * speed * delta_time);
    if (is_a_pressed) transform().translate(-right * speed * delta_time);

    camera->rotate_pitch(pending_pitch * mouse_sensitivity * delta_time);
    pending_pitch = 0;
    camera->rotate_yaw(pending_yaw * mouse_sensitivity * delta_time);
    pending_yaw = 0;
}
