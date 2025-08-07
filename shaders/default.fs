#version 300 es

precision highp float;


in vec4 f_col;

out vec4 fragColor;


void main() {
    fragColor = f_col;
}
