#version 300 es

precision highp float;


in vec2 f_uv;

out vec4 fragColor;

uniform sampler2D color_data;
uniform sampler2D depth_data;

float linearise_depth(float d, float zNear, float zFar) {
    float z_n = 2.0 * d - 1.0;
    return 2.0 * zNear * zFar / (zFar + zNear - z_n * (zFar - zNear));
}

void main() {
    // 
    // To do: give near and far plane as uniforms
    // 

    float depth = 1.0f - linearise_depth(texture(depth_data, f_uv).x, -0.3f, -500.0f);

    // Linear fog
    // float max = 200.0f;
    // float min = 100.0f;
    // float fog = clamp((max - depth) / (max - min), 0.0f, 1.0f);

    // Exponential fog
    float strength = 8.0f;
    float far = 500.0f;
    float fog = exp(-pow(strength * depth / far, 2.0f));

    vec4 fog_color = vec4(0.7f, 0.7f, 1.0f, 1.0f);
    vec4 scene_color = texture(color_data, f_uv);
    fragColor = mix(fog_color, scene_color, fog);


    ////// Debugging

    // float depth = texture(depth_data, f_uv).x / 5.0f;
    // float depth = linearise_depth(texture(depth_data, f_uv).x, 500.0f, 0.3f);
    // fragColor = vec4(depth, depth, depth, 1.0f);
    // fragColor = vec4(1.0f, 1.0f, 1.0f, 1.0f);
    // fragColor = texture(color_data, f_uv);
}
