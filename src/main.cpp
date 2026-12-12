#include <sokol_app.h>
#include <sokol_gfx.h>
#include <sokol_glue.h>
#include <sokol_log.h>

// static std::shared_ptr<scene::SceneManager> scene_manager;
// static std::shared_ptr<events::EventManager> event_manager;
// static std::function<void(const sapp_event*)> sapp_event_cb;

static void init() {
    sg_desc desc = {};
    desc.environment = sglue_environment();
    desc.logger.func = slog_func;
}

static void frame() {}

static void cleanup() {
    // if (scene_manager) {
    //     scene_manager->current().root()->recursive_cleanup();
    //     scene_manager.reset();
    // }
    // if (event_manager) {
    //     event_manager.reset();
    // }
    // sapp_event_cb = nullptr;
    sg_shutdown();
}

static void event(const sapp_event* e) {
    // if (sapp_event_cb) sapp_event_cb(e);
}

sapp_desc sokol_main(int argc, char* argv[]) {
    // event_manager = events::create_event_manager();
    // sapp_event_cb = events::create_sapp_event_cb(*event_manager);

    (void)argc;
    (void)argv;
    sapp_desc desc = {};
    desc.init_cb = init;
    desc.frame_cb = frame;
    desc.cleanup_cb = cleanup;
    desc.event_cb = event;
    desc.width = 1280;
    desc.height = 960;
    desc.icon.sokol_default = true;
    desc.logger.func = slog_func;

    return desc;
}
