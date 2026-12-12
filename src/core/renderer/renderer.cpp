#include "renderer.h"

#include <sokol_glue.h>

#include <iostream>

#include "core/renderer/default_pipeline/default_pipeline.h"
#include "core/renderer/resources/mesh.h"

renderer::Renderer::Renderer(sg_filter texture_filter) {
    sg_pipeline_desc pipeline_desc = {};
    pipeline_desc.shader = sg_make_shader(default_pipeline_shader_desc(sg_query_backend()));
    pipeline_desc.index_type = INDEX_TYPE;
    pipeline_desc.depth = {.compare = SG_COMPAREFUNC_LESS_EQUAL, .write_enabled = true};
    pipeline_desc.layout.attrs[ATTR_default_pipeline_v_position] = {.format =
                                                                        VERTEX_POSITION_FORMAT};
    pipeline_desc.layout.attrs[ATTR_default_pipeline_v_normal] = {.format = VERTEX_NORMAL_FORMAT};
    pipeline_desc.layout.attrs[ATTR_default_pipeline_v_uv] = {.format = VERTEX_UV_FORMAT};
    default_pipeline = sg_make_pipeline(pipeline_desc);

    sg_sampler_desc sampler_desc = {};
    sampler_desc.min_filter = texture_filter;
    sampler_desc.mag_filter = texture_filter;
    sampler_desc.mipmap_filter = texture_filter;
    default_sampler = sg_make_sampler(sampler_desc);

    pass_action = {};
    pass_action.colors[0] = {.load_action = SG_LOADACTION_CLEAR,
                             .clear_value = {0.0, 0.0, 0.0, 1.0}};
}

void renderer::Renderer::begin_pass() {
    sg_pass pass = {};
    pass.action = pass_action;
    pass.swapchain = sglue_swapchain();
    sg_begin_pass(&pass);
}

renderer::Renderer::~Renderer() {
    sg_destroy_pipeline(default_pipeline);
    sg_destroy_sampler(default_sampler);
}

void renderer::Renderer::draw_frame(HMM_Mat4 view_projection_matrix) {
    sg_apply_pipeline(default_pipeline);
    for (auto& instance : queue) {
        if (sg_query_buffer_state(instance.mesh->index_buffer) == SG_RESOURCESTATE_INVALID) {
            std::cout << "index_buffer invalid" << std::endl;
            continue;
        }
        if (sg_query_buffer_state(instance.mesh->vertex_buffer) == SG_RESOURCESTATE_INVALID) {
            std::cout << "vertex_buffer invalid" << std::endl;
            continue;
        }
        if (sg_query_view_state(instance.material->diffuse) == SG_RESOURCESTATE_INVALID) {
            std::cout << "diffuse view invalid" << std::endl;
            continue;
        }
        if (sg_query_sampler_state(default_sampler) == SG_RESOURCESTATE_INVALID) {
            std::cout << "sampler invalid" << std::endl;
            continue;
        }
        sg_bindings bind = {};
        bind.index_buffer = instance.mesh->index_buffer;
        bind.vertex_buffers[0] = instance.mesh->vertex_buffer;
        bind.samplers[0] = default_sampler;
        bind.views[0] = instance.material->diffuse;
        sg_apply_bindings(&bind);

        vs_params_t vs_params = {};
        vs_params.mvp = view_projection_matrix * instance.model_matrix;
        sg_apply_uniforms(UB_vs_params, SG_RANGE(vs_params));

        fs_params_t fs_params = {};
        fs_params.diffuse_color = instance.material->diffuse_color;
        sg_apply_uniforms(UB_fs_params, SG_RANGE(fs_params));
        sg_draw(0, instance.mesh->index_number, 1);
    }
}

std::shared_ptr<renderer::Renderer> renderer::create_renderer(sg_filter texture_filter) {
    return std::make_shared<renderer::Renderer>(texture_filter);
}
