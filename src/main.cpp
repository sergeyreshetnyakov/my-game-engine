#include <memory>

#include "HandmadeMath.h"
#include "core/events/event_manager.h"
#include "core/events/sokol_events_adapter.h"
#include "core/physics/physics_world.h"
#include "core/renderer/renderer.h"
#include "core/renderer/resources/material.h"
#include "core/scene/node_index.h"
#include "core/scene/nodes/node3d/camera/camera.h"
#include "core/scene/nodes/node3d/mesh/primitives.h"
#include "core/scene/nodes/node3d/physics/collider.h"
#include "core/scene/nodes/node3d/physics/rigid_body.h"
#include "core/scene/nodes/node3d/physics/static_body.h"
#include "core/scene/scene.h"
#include "core/scene/scene_manager.h"
#include "features/player_controller.h"
#include "sokol_app.h"
#include "sokol_gfx.h"
#include "sokol_glue.h"
#include "sokol_log.h"

static std::shared_ptr<events::EventManager> event_manager;
static std::function<void(const sapp_event*)> sapp_event_cb;

static std::shared_ptr<scene::SceneManager> scene_manager;

static void init() {
    event_manager = events::create_event_manager();
    sapp_event_cb = events::create_sapp_event_cb(*event_manager);

    auto node_index = scene::create_node_index();
    auto root = scene::create_node("Root", *node_index);
    auto camera = scene::create_camera("MainCamera", *node_index, 1280.0f / 960.0f);
    camera->transform().set_position(HMM_V3(0.0f, 2.0f, 8.0f));
    auto rnd = renderer::create_renderer(SG_FILTER_LINEAR);
    auto scene = scene::create_scene(root, camera, rnd);

    scene_manager = scene::create_scene_manager(scene, *event_manager);

    auto ground_material = renderer::create_material(HMM_V4(0.2f, 0.3f, 0.2f, 1.0f));
    auto box_material = renderer::create_material(HMM_V4(0.8f, 0.4f, 0.2f, 1.0f));
    auto sphere_material = renderer::create_material(HMM_V4(0.2f, 0.6f, 0.8f, 1.0f));

    auto ground = scene::create_static_body(scene->physics_world());
    ground->name = "Ground";
    ground->transform().set_position(HMM_V3(0.0f, -1.0f, 0.0f));
    ground->add_child(scene::create_box_collider(20.0f, 1.0f, 20.0f));

    auto ground_mesh = scene::create_box("GroundMesh", *node_index, scene->renderer(),
                                         ground_material, 40.0f, 2.0f, 40.0f, 1);
    ground_mesh->transform().set_position(HMM_V3(0.0f, -1.0f, 0.0f));
    root->add_child(ground);
    root->add_child(ground_mesh);

    auto player =
        create_player_controller("Player", scene->physics_world(), *event_manager, 5.0f, 0.005f);
    player->transform().set_position(HMM_V3(0.0f, 2.0f, 8.0f));
    player->add_child(scene::create_capsule_collider(0.4f, 0.8f));

    player->add_child(camera);
    camera->transform().set_position(HMM_V3(0.0f, 1.6f, 0.0f));

    root->add_child(player);

    for (int i = 0; i < 5; ++i) {
        auto box = scene::create_rigid_body(scene->physics_world());
        box->name = "Box" + std::to_string(i);
        box->transform().set_position(HMM_V3(-2.0f + i * 1.0f, 3.0f + i * 0.5f, 0.0f));
        box->add_child(scene::create_box_collider(0.5f, 0.5f, 0.5f));

        auto box_mesh = scene::create_box("BoxMesh" + std::to_string(i), *node_index,
                                          scene->renderer(), box_material, 1.0f, 1.0f, 1.0f, 1);
        box->add_child(box_mesh);

        root->add_child(box);
    }

    for (int i = 0; i < 3; ++i) {
        auto sphere = scene::create_rigid_body(scene->physics_world());
        sphere->name = "Sphere" + std::to_string(i);
        sphere->transform().set_position(HMM_V3(3.0f, 2.0f + i * 1.0f, -2.0f));
        sphere->add_child(scene::create_sphere_collider(0.5f));

        auto sphere_mesh = scene::create_sphere("SphereMesh" + std::to_string(i), *node_index,
                                                scene->renderer(), sphere_material, 0.5f, 16, 16);
        sphere->add_child(sphere_mesh);

        root->add_child(sphere);
    }

    root->recursive_init();
}

static void frame() {
    const float delta_time = (float)sapp_frame_duration();

    scene_manager->current().physics_world()->step(delta_time, 4.0f);
    scene_manager->current().root()->recursive_frame(delta_time);

    scene_manager->current().renderer()->begin_pass();
    scene_manager->current().renderer()->draw_frame(
        scene_manager->current().camera()->get_view_projection_matrix());
    scene_manager->current().renderer()->end_pass();
    scene_manager->current().renderer()->commit();
}

static void cleanup() {
    scene_manager->current().root()->recursive_cleanup();
    scene_manager.reset();
    event_manager.reset();
    sapp_event_cb = nullptr;
    sg_shutdown();
}

static void event(const sapp_event* e) {
    if (sapp_event_cb) sapp_event_cb(e);
}

sapp_desc sokol_main(int argc, char* argv[]) {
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
