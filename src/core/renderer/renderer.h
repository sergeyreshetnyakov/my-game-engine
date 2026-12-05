#pragma once
#include <HandmadeMath.h>
#include <sokol_gfx.h>

#include <memory>
#include <vector>

#include "resources/material.h"
#include "resources/mesh.h"

namespace renderer {

struct Instance {
    Mesh* mesh;
    Material* material;
    HMM_Mat4 model_matrix;
};

class Renderer {
   private:
    std::vector<Instance> queue;
    sg_pipeline default_pipeline;
    sg_sampler default_sampler;
    sg_pass_action pass_action;

   public:
    Renderer(sg_filter texture_filter);
    ~Renderer();

    void push_instance_to_queue(Instance instance) { queue.push_back(instance); }
    void begin_pass();
    void draw_frame(HMM_Mat4 view_projection_matrix);
    void end_pass() {
        queue.clear();
        sg_end_pass();
    }
    void commit() { sg_commit(); }
    // sg_pipeline get_default_pipeline() { return default_pipeline; }
    // sg_sampler get_default_sampler() { return default_sampler; }
};

std::shared_ptr<Renderer> create_renderer(sg_filter texture_filter);
};  // namespace renderer
