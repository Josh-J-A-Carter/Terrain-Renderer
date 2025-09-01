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
uniform sampler2D amplitude_data;

uniform int chunk_radius;
uniform int chunk_x;
uniform int chunk_z;

float height(vec2 uv) {
    return texture(height_data, uv).x * (1.0f - texture(amplitude_data, uv).x);
}

void main() {
    // Map UV for this chunk segment, into the entire grid of chunks
    float num_chunks = float(2 * chunk_radius - 1);
    vec2 uv = v_uv / num_chunks;
    uv = uv + vec2(float(chunk_x) / num_chunks, float(chunk_z) / num_chunks);
    f_uv = uv;

    // World position
    vec4 world_pos = mat_modl * vec4(v_pos.x, v_pos.y, v_pos.z, 1.0f);
    float x = world_pos.x;
    float z = world_pos.z;

    float y = height(uv);
    // float y = 0.0f;

    const float max_height = 30.0f;
    world_pos = vec4(x, y * max_height, z, 1.0f);
    gl_Position = mat_proj * mat_view * world_pos;    


    // Normal vector

////    // WARNING: Magic number! I am lazy; 2433 is the number of pixels in the noise texture.
////    // This depends on the radius of chunk loading, so it really should be a uniform


// never mind, use: ivec2 t = textureSize(height_data, 0);
// 

    const float delta = 1.0f / 2433.0f;
 
    vec3 dx = vec3(2.0f * delta, height(uv + vec2(delta, 0.0f)) - height(uv - vec2(delta, 0.0f)), 0.0f);  
    vec3 dz = vec3(0.0f, height(uv + vec2(0.0f, delta)) - height(uv - vec2(0.0f, delta)), 2.0f * delta);

    f_normal = cross(dx, dz);
}
