#version 300 es

precision highp float;


in vec3 f_normal;
in vec2 f_uv;

out vec4 fragColor;


uniform sampler2D height_data;
uniform sampler2D amplitude_data;
uniform sampler2D moisture_data;
uniform sampler2D temperature_data;

float height(vec2 uv) {
    return texture(height_data, uv).x * (1.0f - texture(amplitude_data, uv).x);
}

float smoothmap(float t) {
    return ((6.0f * t - 15.0f) * t + 10.0f) * t * t * t;
}

void main() {
    
    ////// Basic lighting model
    const vec3 dir = vec3(0.0f, -1.0f, -0.5f);

    const vec4 lowerCol = vec4(0.4f, 0.4f, 0.4f, 1.0f);
    const vec4 upperCol = vec4(1.2f, 1.2f, 1.2f, 1.0f);

    const vec4 dryCol = vec4(1.0f, 0.6f, 0.3f, 1.0f);
    const vec4 wetCol = vec4(0.3f, 0.8f, 0.4f, 1.0f);

    const vec4 coldCol = vec4(0.6f, 0.9f, 1.0f, 1.0f);
    const vec4 warmCol = vec4(1.0f, 0.8f, 0.7f, 1.0f);


    float light = dot(normalize(f_normal), dir);
    if (light < 0.0) light = 0.0f;
    light += 0.1f;

    ///// Cool idea but link to player's exact position, not uv distance lol
    // float uv_dist = length(f_uv - vec2(0.5f, 0.5f));
    // light += 1.0f * 2 * uv_dist * uv_dist;

    float altitude = height(f_uv);
    float moisture = texture(moisture_data, f_uv).x;
    float temperature = texture(temperature_data, f_uv).x;

    vec4 col = mix(dryCol, wetCol, smoothmap(moisture));
    // col = col * mix(coldCol, warmCol, temperature);
    col = mix(col, upperCol, altitude * altitude * altitude);

    fragColor = vec4(col.xyz * light, 1.0f);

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
