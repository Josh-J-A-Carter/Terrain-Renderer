#version 300 es

precision highp float;


in vec4 f_col;

out vec4 fragColor;


uniform vec3 terrain_color;


void main() {
    fragColor = vec4(terrain_color.xyz, 1.0f);
}
