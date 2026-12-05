#include "primitives.h"

#include <sokol_gfx.h>
#include <util/sokol_shape.h>

#include <cassert>
#include <vector>

#include "core/renderer/resources/mesh.h"

struct sshape_vertex_t {
    float position[3];
    int8_t normal[4];
    uint16_t uv[2];
};

const sshape_optional_components_t PRIMIRIVE_VERTEX_COMPONENTS = {
    .normals = true, .texcoords = true, .colors = false};

static std::vector<renderer::Vertex> convert_sshape_vertices(
    const std::vector<sshape_vertex_t>& packed) {
    std::vector<renderer::Vertex> vertices(packed.size());
    for (size_t i = 0; i < packed.size(); ++i) {
        vertices[i] = renderer::Vertex{
            .position = {packed[i].position[0], packed[i].position[1], packed[i].position[2]},
            .normal = {packed[i].normal[0] / 127.0f, packed[i].normal[1] / 127.0f,
                       packed[i].normal[2] / 127.0f},
            .uv = {packed[i].uv[0] / 65535.0f, packed[i].uv[1] / 65535.0f}};
    }
    return vertices;
}

template <typename SizesLambda, typename BuildLambda>
static std::shared_ptr<renderer::Mesh> make_mesh(SizesLambda&& get_sizes, BuildLambda&& build) {
    const size_t vertex_size = sshape_vertex_size(&PRIMIRIVE_VERTEX_COMPONENTS);
    const sshape_sizes_t buffers_sizes = get_sizes(vertex_size);

    std::vector<sshape_vertex_t> raw_vertices(buffers_sizes.vertices.size /
                                              sizeof(sshape_vertex_t));
    std::vector<renderer::index_t> indices(buffers_sizes.indices.size / sizeof(renderer::index_t));

    sshape_state_t state = {};
    state.vertices.buffer = {.ptr = raw_vertices.data(), .size = buffers_sizes.vertices.size};
    state.indices.buffer = {.ptr = indices.data(), .size = buffers_sizes.indices.size};
    state.disable.texcoords = !PRIMIRIVE_VERTEX_COMPONENTS.texcoords;
    state.disable.normals = !PRIMIRIVE_VERTEX_COMPONENTS.normals;
    state.disable.colors = !PRIMIRIVE_VERTEX_COMPONENTS.colors;

    build(&state);
    assert(state.valid);

    auto vertices = convert_sshape_vertices(raw_vertices);
    return std::make_shared<renderer::Mesh>(
        vertices.data(), vertices.size() * sizeof(renderer::Vertex), indices.data(),
        static_cast<renderer::index_number_t>(indices.size()));
}

std::shared_ptr<renderer::Mesh> renderer::create_plane_mesh(float width, float depth,
                                                            uint32_t tiles) {
    sshape_plane_t plane = {};
    plane.width = width;
    plane.depth = depth;
    plane.tiles = tiles;
    return make_mesh([&](size_t vs) { return sshape_plane_sizes(tiles, vs); },
                     [&](sshape_state_t* s) { sshape_build_plane(s, &plane); });
}

std::shared_ptr<renderer::Mesh> renderer::create_box_mesh(float width, float height, float depth,
                                                          uint32_t tiles) {
    sshape_box_t box = {};
    box.width = width;
    box.height = height;
    box.depth = depth;
    box.tiles = tiles;
    return make_mesh([&](size_t vs) { return sshape_box_sizes(tiles, vs); },
                     [&](sshape_state_t* s) { sshape_build_box(s, &box); });
}

std::shared_ptr<renderer::Mesh> renderer::create_sphere_mesh(float radius, uint32_t slices,
                                                             uint32_t stacks) {
    sshape_sphere_t sphere = {};
    sphere.radius = radius;
    sphere.slices = slices;
    sphere.stacks = stacks;
    return make_mesh([&](size_t vs) { return sshape_sphere_sizes(slices, stacks, vs); },
                     [&](sshape_state_t* s) { sshape_build_sphere(s, &sphere); });
}

std::shared_ptr<renderer::Mesh> renderer::create_cylinder_mesh(float radius, float height,
                                                               uint32_t slices, uint32_t stacks) {
    sshape_cylinder_t cylinder = {};
    cylinder.radius = radius;
    cylinder.height = height;
    cylinder.slices = slices;
    cylinder.stacks = stacks;
    return make_mesh([&](size_t vs) { return sshape_cylinder_sizes(slices, stacks, vs); },
                     [&](sshape_state_t* s) { sshape_build_cylinder(s, &cylinder); });
}

std::shared_ptr<renderer::Mesh> renderer::create_torus_mesh(float radius, float ring_radius,
                                                            uint16_t sides, uint16_t rings) {
    sshape_torus_t torus = {};
    torus.radius = radius;
    torus.ring_radius = ring_radius;
    torus.sides = sides;
    torus.rings = rings;
    return make_mesh([&](size_t vs) { return sshape_torus_sizes(sides, rings, vs); },
                     [&](sshape_state_t* s) { sshape_build_torus(s, &torus); });
}
