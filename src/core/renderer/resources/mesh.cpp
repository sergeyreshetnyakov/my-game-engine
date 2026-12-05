#include "mesh.h"

renderer::Mesh::Mesh(Vertex* vertices, size_t vertices_size, index_t* indices,
                     index_number_t _index_number) {
    index_number = _index_number;
    sg_buffer_desc index_buffer_desc = {};
    index_buffer_desc.usage.index_buffer = true;
    index_buffer_desc.data = {
        .ptr = indices,
        .size = sizeof(index_t) * index_number,
    };
    index_buffer = sg_make_buffer(&index_buffer_desc);

    sg_buffer_desc vertex_buffer_desc = {};
    vertex_buffer_desc.data = {
        .ptr = vertices,
        .size = vertices_size,
    };
    vertex_buffer = sg_make_buffer(&vertex_buffer_desc);
}

renderer::Mesh::~Mesh() {
    sg_destroy_buffer(vertex_buffer);
    sg_destroy_buffer(index_buffer);
}
