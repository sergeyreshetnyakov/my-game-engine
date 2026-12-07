#include <sokol_app.h>
#include <sokol_gfx.h>
#include <sokol_glue.h>
#include <sokol_log.h>
#include <stdlib.h>

#include <functional>
#include <memory>

#include "HandmadeMath.h"
#include "core/events/event_manager.h"
#include "core/events/sokol_events_adapter.h"
#include "core/physics/physics_world.h"
#include "core/renderer/renderer.h"
#include "core/renderer/resources/material.h"
#include "core/renderer/resources/texture.h"
#include "core/scene/node.h"
#include "core/scene/node3d/camera/camera.h"
#include "core/scene/node3d/mesh/primitives.h"
#include "core/scene/node3d/node3d.h"
#include "core/scene/node3d/physics/collider.h"
#include "core/scene/node3d/physics/physical_body.h"
#include "core/scene/scene.h"
#include "core/scene/scene_manager.h"
#include "features/player_controller.h"

static std::shared_ptr<scene::SceneManager> scene_manager;
static std::shared_ptr<events::EventManager> event_manager;
static std::function<void(const sapp_event*)> sapp_event_cb;

static std::shared_ptr<scene::Scene> create_scene() {
    auto renderer = renderer::create_renderer(SG_FILTER_LINEAR);
    auto physics = physics::create_physics_world(10.0);
    auto root = scene::create_node3d("root");

    auto camera = scene::create_camera("camera", sapp_widthf() / sapp_heightf());
    auto collider = scene::create_capsule_collider(0.5, 1);
    auto player = create_player_controller(*event_manager, physics, 2.5, 0.0, 0.05);
    player->add_child(collider);
    player->add_child(camera);
    root->add_child(player);

    player->transform().set_position(HMM_Vec3{0.0, 0.0, 0.0});

    auto texture = renderer::create_texture_from_file("textures/wooden_crate.jpg");
    auto material = renderer::create_material(texture, HMM_Vec4{1.0, 1.0, 1.0, 1.0});

    auto floor = scene::create_physical_body(physics, 0);
    auto floor_mesh = scene::create_box("box_mesh", renderer, material, 50, 1, 50, 1);
    auto floor_collider = scene::create_box_collider(50, 1, 50);
    floor->add_child(floor_mesh);
    floor->add_child(floor_collider);
    root->add_child(floor);
    floor->transform().set_position(HMM_Vec3{0.0, 5.0, 0.0});

    auto floor1 = scene::create_physical_body(physics, 0);
    auto floor1_mesh = scene::create_box("box_mesh", renderer, material, 50, 1, 50, 1);
    auto floor1_collider = scene::create_box_collider(50, 1, 50);
    floor1->add_child(floor1_mesh);
    floor1->add_child(floor1_collider);
    root->add_child(floor1);
    floor1->transform().set_position(HMM_Vec3{0.0, -5.0, 0.0});

    auto box1 = scene::create_physical_body(physics, 1);
    auto box1_mesh = scene::create_box("box1", renderer, material, 1, 1, 1, 1);
    auto box1_collider = scene::create_box_collider(1, 1, 1);
    box1->add_child(box1_mesh);
    box1->add_child(box1_collider);
    root->add_child(box1);
    box1->transform().set_position(HMM_Vec3{0.0, 0.0, 3.0});

    auto box2 = scene::create_box("box2", renderer, material, 1, 1, 1, 1);
    box2->transform().set_position(HMM_Vec3{0.0, 0.0, -3.0});
    root->add_child(box2);

    auto box3 = scene::create_box("box3", renderer, material, 1, 1, 1, 1);
    box3->transform().set_position(HMM_Vec3{3.0, 0.0, 0.0});
    root->add_child(box3);

    auto box4 = scene::create_box("box4", renderer, material, 1, 1, 1, 1);
    box4->transform().set_position(HMM_Vec3{-3.0, 0.0, 0.0});
    root->add_child(box4);

    auto scene = scene::create_scene(root, camera, renderer, physics);

    return scene;
}

static void init() {
    sg_desc desc = {};
    desc.environment = sglue_environment();
    desc.logger.func = slog_func;
    sg_setup(&desc);
    sapp_lock_mouse(true);

    auto scene = create_scene();
    scene_manager = scene::create_scene_manager(scene, *event_manager);

    scene_manager->current().root()->recursive_init();
}

static void frame() {
    float delta_time = sapp_frame_duration();

    scene_manager->update();

    scene_manager->current().root()->recursive_frame(delta_time);
    scene_manager->current().physics_world()->process_physics(1.0 / 60.0);
    scene_manager->current().renderer()->begin_pass();
    scene_manager->current().renderer()->draw_frame(
        scene_manager->current().camera()->get_view_projection_matrix());
    scene_manager->current().renderer()->end_pass();
    scene_manager->current().renderer()->commit();
}

static void cleanup() {
    if (scene_manager) {
        scene_manager->current().root()->recursive_cleanup();
        scene_manager.reset();
    }
    if (event_manager) {
        event_manager.reset();
    }
    sapp_event_cb = nullptr;
    sg_shutdown();
}

static void event(const sapp_event* e) {
    if (sapp_event_cb) sapp_event_cb(e);
}

sapp_desc sokol_main(int argc, char* argv[]) {
    event_manager = events::create_event_manager();
    sapp_event_cb = events::create_sapp_event_cb(*event_manager);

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
