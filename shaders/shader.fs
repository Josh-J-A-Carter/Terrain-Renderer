#version 300 es

precision highp float;


in vec4 f_col;
in vec3 f_normal;

out vec4 fragColor;


uniform vec3 terrain_color;


void main() {
    vec3 dir = vec3(0, -0.25, -1);

    float light = dot(f_normal, dir);
    if (light < 0.0) light = 0.0;
    light += 0.1;
    fragColor = vec4(terrain_color.xyz * light, 1.0f);
}
