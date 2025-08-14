#version 300 es

precision highp float;


in vec3 f_normal;
in vec2 f_uv;

out vec4 fragColor;


uniform vec3 terrain_color;
uniform sampler2D height_data;



void main() {
    ////// Basic lighting model
    const vec3 dir = vec3(0, -1, -0.5);

    const vec4 lowerCol = vec4(0.4, 0.3, 0.2, 1.0);
    const vec4 upperCol = vec4(0.9, 1.0, 1.0, 1.0f);

    float light = dot(normalize(f_normal), dir);
    if (light < 0.0) light = 0.0;
    light += 0.1;
    
    float height = texture(height_data, f_uv).x;
    fragColor = vec4(mix(lowerCol, upperCol, height * height).xyz * light, 1.0f);


    ////// Debugging

    // normals
    // vec3 n = normalize(f_normal);
    // fragColor = vec4(n.x, n.y, n.z, 1.0f);

    // uv
    // vec2 val = texture(height_data, f_uv).xy;
    // fragColor = vec4(val.xy, 0.0f, 1.0f);

    // raw noise
    // float val = texture(height_data, f_uv).x;
    // fragColor = vec4(val, val, val, 1.0f);
}
