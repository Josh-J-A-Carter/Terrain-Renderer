#version 300 es

precision highp float;


in vec2 f_uv;

out vec4 fragColor;

uniform int chunk_diameter;
uniform ivec2 chunk_centre;

uniform uint map_seed;
uniform float base_freq;
uniform float base_ampl;
uniform float base_noise;


uint pcg_hash(uint seed) {
    uint state = map_seed * seed * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

vec2 randv(vec2 v_in) {
    const uint MAX_INT = 4294967295u;
    // Terrain was repeating but only in -x, -z directions
    // => uint(x) is mapped to same value for all x < 0.
    // But if you try uint(x + float(MAX_INT / 2u)), float doesn't have enough precision
    // so it becomes identical to surrounding values.
    // Thus, need to cast x to int, *then* move away from 0, and turn back into uint.
    uint x = uint(int(v_in.x) + int(MAX_INT / 2u));
    uint y = uint(int(v_in.y) + int(MAX_INT / 2u));
    float theta = float(pcg_hash(pcg_hash(x) + y)) / float(MAX_INT);
    theta *= 2.0f * 3.14159f;

    return vec2(cos(theta), sin(theta));
}

float smoothmap(float t) {
    return ((6.0f * t - 15.0f) * t + 10.0f) * t * t * t;
}

float perlin(float x_in, float y_in, float freq) {
    // Find the chunk that this fragment lives in
    // float x_raw = x_in * float(chunk_diameter) * freq + float(chunk_centre.x) * freq;
    // float y_raw = y_in * float(chunk_diameter) * freq + float(chunk_centre.y) * freq;
    // int x = int(x_raw);
    // int y = int(y_raw);
    // if (x_raw <= 0.0f) x = x - 1;
    // if (y_raw <= 0.0f) y = y - 1;

    const int offset = 100000;
    float x_raw = x_in * float(chunk_diameter) * freq + float(chunk_centre.x + offset) * freq;
    float y_raw = y_in * float(chunk_diameter) * freq + float(chunk_centre.y + offset) * freq;
    int x = int(x_raw);
    int y = int(y_raw);
    if (x_raw <= 0.0f) x = x - 1;
    if (y_raw <= 0.0f) y = y - 1;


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
    float dx = fract(x_raw);
    float dy = fract(y_raw);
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
    float noise = base_noise;
    float freq = base_freq;
    float ampl = base_ampl;

    for (int iter = 0 ; iter < 7 ; iter += 1) {
        noise += ampl * perlin(f_uv.x, f_uv.y, freq);
        freq *= 2.0f;
        ampl *= 0.5f;
    }

    fragColor = vec4(noise, noise, noise, 1.0f);
}
