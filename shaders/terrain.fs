#version 300 es

precision highp float;


in vec3 f_normal;
in vec2 f_uv;

out vec4 fragColor;


uniform vec3 terrain_color;
uniform sampler2D height_data;

void main() {
    vec3 dir = vec3(0, -0.25, -1);

    float light = dot(f_normal, dir);
    if (light < 0.0) light = 0.0;
    light += 0.1;
    fragColor = vec4(terrain_color.xyz * light, 1.0f);
    // fragColor = vec4(f_uv.x, f_uv.y, 0.0f, 1.0f);

    // uv
    // vec2 val = texture(height_data, f_uv).xy;
    // fragColor = vec4(val.xy, 0.0f, 1.0f);

    // raw noise
    // float val = texture(height_data, f_uv).x;
    // fragColor = vec4(val, val, val, 1.0f);
}
