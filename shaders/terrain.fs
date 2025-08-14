#version 300 es

precision highp float;


in vec3 f_normal;
in vec2 f_uv;

out vec4 fragColor;


uniform vec3 terrain_color;
uniform sampler2D height_data;



void main() {
    vec3 dir = vec3(0, -0.5, -1);

    float light = dot(normalize(f_normal), dir);
    if (light < 0.0) light = 0.0;
    light += 0.1;
    // fragColor = vec4(terrain_color.xyz * light, 1.0f);
    fragColor = vec4(vec3(0.8, 0.6, 0.4) * light, 1.0f);
    // fragColor = vec4(f_uv.x, f_uv.y, 0.0f, 1.0f);

    vec3 n = normalize(f_normal);
    fragColor = vec4(n.x, n.y, n.z, 1.0f);

    // uv
    // vec2 val = texture(height_data, f_uv).xy;
    // fragColor = vec4(val.xy, 0.0f, 1.0f);

    // raw noise
    // float val = texture(height_data, f_uv).x;
    // fragColor = vec4(val, val, val, 1.0f);
}
