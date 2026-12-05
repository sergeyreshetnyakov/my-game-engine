#pragma once
#include "event_manager.h"
#include "sokol_app.h"

namespace events {
struct event_input_key_down {
    sapp_keycode keycode;
    bool is_repeat;
    uint32_t modifiers;
};

struct event_input_key_up {
    sapp_keycode keycode;
    uint32_t modifiers;
};

struct event_input_mouse_motion {
    float x, y;
    float dx, dy;
};

struct event_input_mouse_button_down {
    sapp_mousebutton button;
    float x, y;
};

struct event_input_mouse_button_up {
    sapp_mousebutton button;
    float x, y;
};

struct event_input_mouse_scroll {
    float scroll_x, scroll_y;
};

std::function<void(const sapp_event*)> create_sapp_event_cb(events::EventManager& events);
};  // namespace events
