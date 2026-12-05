#pragma once
#include <sokol_gfx.h>

namespace renderer {
using index_number_t = uint16_t;
using index_t = uint16_t;
const sg_index_type INDEX_TYPE = SG_INDEXTYPE_UINT16;

const sg_vertex_format VERTEX_POSITION_FORMAT = SG_VERTEXFORMAT_FLOAT3;
const sg_vertex_format VERTEX_NORMAL_FORMAT = SG_VERTEXFORMAT_FLOAT3;
const sg_vertex_format VERTEX_UV_FORMAT = SG_VERTEXFORMAT_FLOAT2;

struct Vertex {
    float position[3];
    float normal[3];
    float uv[2];
};

class Mesh {
   public:
    sg_buffer index_buffer;
    sg_buffer vertex_buffer;
    index_number_t index_number;

    Mesh(Vertex* vertices, size_t vertices_size, index_t* indices, index_number_t _index_number);
    ~Mesh();
};
};  // namespace renderer
