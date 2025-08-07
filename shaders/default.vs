#version 300 es

precision highp float;

layout (location = 0) in vec3 v_pos;
layout (location = 1) in vec3 v_col;

out vec4 f_col;

uniform mat4 mat_modl;
uniform mat4 mat_view;
uniform mat4 mat_proj;

void main() {
    gl_Position = mat_proj * mat_view * mat_modl * vec4(v_pos.x, v_pos.y, v_pos.z, 1.0f);;
    f_col = vec4(v_col.rgb, 1.0f);
}
