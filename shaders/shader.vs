#version 410 core
layout (location = 0) in vec3 v_pos;
layout (location = 1) in vec3 v_col;

out vec4 f_col;

void main() {
    gl_Position = vec4(v_pos.x, v_pos.y, v_pos.z, 1.0);
    f_col = vec4(v_col.rgb, 1.0f);
}
