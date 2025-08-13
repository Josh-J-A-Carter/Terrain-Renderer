#version 300 es

precision highp float;


in vec2 f_uv;

out vec4 fragColor;


uint pcg_hash(uint seed) {
    uint state = seed * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

void main() {
    const uint MAX_INT = 4294967295u;
    uint x = uint(f_uv.x * float(MAX_INT));
    uint y = uint(f_uv.y * float(MAX_INT));
    float rng = float(pcg_hash(pcg_hash(x) + y)) / float(MAX_INT);
    
    fragColor = vec4(rng, rng, rng, 1.0f);
    // fragColor = vec4(f_uv.x, f_uv.y, 0.0f, 1.0f);
}
