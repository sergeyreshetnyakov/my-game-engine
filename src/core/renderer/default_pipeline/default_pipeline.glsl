@ctype vec2 HMM_Vec2
@ctype vec3 HMM_Vec3
@ctype vec4 HMM_Vec4
@ctype mat4 HMM_Mat4
@vs vs
layout (binding = 0) uniform vs_params {
    mat4 mvp;
};
layout (location = 0) in vec3 v_position;
layout (location = 1) in vec3 v_normal;
layout (location = 2) in vec2 v_uv;

out vec3 normal;
out vec2 uv;

void main() {
    gl_Position = mvp * vec4(v_position, 1.0);
    normal = v_normal;
    uv = v_uv;
}
@end

@fs fs
layout (binding = 0) uniform sampler smp;
layout (binding = 0) uniform texture2D diffuse_tex;
layout (binding = 1) uniform fs_params {
    vec4 diffuse_color;
};

in vec3 normal;
in vec2 uv;

out vec4 frag_color;

void main() {
    frag_color = texture(sampler2D(diffuse_tex, smp), uv) * diffuse_color;
}
@end

@program default_pipeline vs fs
