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

uniform int chunk_radius;
uniform int chunk_x;
uniform int chunk_z;

void main() {
    vec4 world_pos = mat_modl * vec4(v_pos.x, v_pos.y, v_pos.z, 1.0f);
    float x = world_pos.x;
    float z = world_pos.z;
    // Map UV for this chunk segment, into the entire grid of chunks
    float num_chunks = float(2 * chunk_radius - 1);
    vec2 uv = v_uv / num_chunks;
    uv = uv + vec2(float(chunk_x) / num_chunks, float(chunk_z) / num_chunks);

    float y = texture(height_data, uv).x * 20.0f;
    // float y = 0.0f;
    f_uv = uv;
    
    // float y = sin(x + sin(z + 0.1 * sin(x)));

    // vec3 dx = vec3(1, cos(x + sin(z + 0.1*sin(x))) * (1 + cos(z + 0.1*sin(x)) * 0.1 * cos(x)), 0);
    // vec3 dz = vec3(0, cos(x + sin(z + 0.1*sin(x))) * cos(z + 0.1*sin(x)), 1);

    // Approximate the normal at this vertex
    const float delta = 0.05f;
    vec3 p = vec3(0, texture(height_data, uv).x, 0);

    vec3 dx = vec3(delta, texture(height_data, uv + vec2(delta, 0.0f)).x, 0);
    dx = (dx - p) / delta;
    
    vec3 dz = vec3(0, texture(height_data, uv + vec2(0.0f, delta)).x, delta);
    dz = (dz - p) / delta;

    f_normal = cross(dx, dz);

    world_pos = vec4(x, y, z, 1.0f);

    gl_Position = mat_proj * mat_view * world_pos;
}
