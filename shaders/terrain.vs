#version 300 es

precision highp float;

layout (location = 0) in vec3 v_pos;
layout (location = 1) in vec2 v_uv;

out vec3 f_normal;
out vec2 f_uv;

uniform mat4 mat_modl;
uniform mat4 mat_view;
uniform mat4 mat_proj;

uniform sampler2D height_data;

void main() {
    vec4 world_pos = mat_modl * vec4(v_pos.x, v_pos.y, v_pos.z, 1.0f);
    float x = world_pos.x;
    float z = world_pos.z;
    float y = texture(height_data, v_uv).x * 2.0f;
    f_uv = v_uv;
    
    // float y = sin(x + sin(z + 0.1 * sin(x)));

    vec3 dx = vec3(1, cos(x + sin(z + 0.1*sin(x))) * (1 + cos(z + 0.1*sin(x)) * 0.1 * cos(x)), 0);
    vec3 dz = vec3(0, cos(x + sin(z + 0.1*sin(x))) * cos(z + 0.1*sin(x)), 1);

    f_normal = cross(dx, dz);

    world_pos = vec4(x, y, z, 1.0f);

    gl_Position = mat_proj * mat_view * world_pos;
}
