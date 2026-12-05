#include "sokol_events_adapter.h"

std::function<void(const sapp_event*)> events::create_sapp_event_cb(events::EventManager& events) {
    return [&events](const sapp_event* e) {
        switch (e->type) {
            case SAPP_EVENTTYPE_KEY_DOWN: {
                event_input_key_down payload = {
                    .keycode = e->key_code, .is_repeat = e->key_repeat, .modifiers = e->modifiers};
                events.emit(payload);
                break;
            }
            case SAPP_EVENTTYPE_KEY_UP: {
                event_input_key_up payload = {.keycode = e->key_code, .modifiers = e->modifiers};
                events.emit(payload);
                break;
            }
            case SAPP_EVENTTYPE_MOUSE_MOVE: {
                event_input_mouse_motion payload = {
                    .x = e->mouse_x,
                    .y = e->mouse_y,
                    .dx = e->mouse_dx,
                    .dy = e->mouse_dy,
                };
                events.emit(payload);
                break;
            }
            case SAPP_EVENTTYPE_MOUSE_DOWN: {
                event_input_mouse_button_down payload = {
                    .button = e->mouse_button,
                    .x = e->mouse_x,
                    .y = e->mouse_y,
                };
                events.emit(payload);
                break;
            }
            case SAPP_EVENTTYPE_MOUSE_UP: {
                event_input_mouse_button_up payload = {
                    .button = e->mouse_button,
                    .x = e->mouse_x,
                    .y = e->mouse_y,
                };
                events.emit(payload);
                break;
            }
            case SAPP_EVENTTYPE_MOUSE_SCROLL: {
                event_input_mouse_scroll payload = {
                    .scroll_x = e->scroll_x,
                    .scroll_y = e->scroll_y,
                };
                events.emit(payload);
                break;
            }
            default:
                break;
        }
    };
}
