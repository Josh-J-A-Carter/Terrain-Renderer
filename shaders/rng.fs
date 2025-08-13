#version 300 es

precision highp float;


in vec2 f_uv;

out vec4 fragColor;

uniform int chunk_diameter;
uniform ivec2 chunk_centre;


uint pcg_hash(uint seed) {
    uint state = seed * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

float rand(float x_in, float y_in) {
    const uint MAX_INT = 4294967295u;
    uint x = uint(x_in * float(MAX_INT));
    uint y = uint(y_in * float(MAX_INT));
    return float(pcg_hash(pcg_hash(x) + y)) / float(MAX_INT);
}

vec2 randv(vec2 v_in) {
    const uint MAX_INT = 4294967295u;
    uint x = uint(v_in.x);
    uint y = uint(v_in.y);
    float theta = float(pcg_hash(pcg_hash(x) + y)) / float(MAX_INT);
    theta *= 2 * 3.14159;

    return vec2(cos(theta), sin(theta));
}

float smoothmap(float t) {
    return ((6 * t - 15) * t + 10) * t * t * t;
}

float perlin(float x_in, float y_in) {
    // Find the chunk that this fragment lives in
    int x = int(x_in * float(chunk_diameter));
    int y = int(y_in * float(chunk_diameter));
    x = x + chunk_centre.x;
    y = y + chunk_centre.y;

    // Thus, corners are at:
    vec2 c1 = vec2(x, y);
    vec2 c2 = vec2(x, y + 1);
    vec2 c3 = vec2(x + 1, y);
    vec2 c4 = vec2(x + 1, y + 1);

    // These have corresponding gradient vectors:
    vec2 g1 = randv(c1);
    vec2 g2 = randv(c2);
    vec2 g3 = randv(c3);
    vec2 g4 = randv(c4);

    // Difference vectors:
    float dx = fract(f_uv.x * float(chunk_diameter));
    float dy = fract(f_uv.y * float(chunk_diameter));
    vec2 d1 = vec2(dx, dy);
    vec2 d2 = vec2(dx, dy-1.0f);
    vec2 d3 = vec2(dx-1.0f, dy);
    vec2 d4 = vec2(dx-1.0f, dy-1.0f);

    // Combine
    float o1 = dot(d1, g1);
    float o2 = dot(d2, g2);
    float o3 = dot(d3, g3);
    float o4 = dot(d4, g4);

    float u = smoothmap(dx);
    float v = smoothmap(dy);
    return mix(mix(o1, o2, v), mix(o3, o4, v), u);
}

void main() {
    // float rng = rand(f_uv.x, f_uv.y);

    float noise = perlin(f_uv.x, f_uv.y);

    fragColor = vec4(noise, noise, noise, 1.0f);
    
    // fragColor = vec4(rng, rng, rng, 1.0f);
    // fragColor = vec4(float(x) / float(chunk_diameter), float(y) / float(chunk_diameter), 0.0f, 1.0f);
    // fragColor = vec4(chunk_centre.x, chunk_centre.y, 0.0f, 1.0f);
    // fragColor = vec4(f_uv.x, f_uv.y, 0.0f, 1.0f);
}
