#version 450
// Fragment shader: interpolates vertex color output.

layout(location = 0) in  vec3 vColor;
layout(location = 0) out vec4 oColor;

void main() {
    oColor = vec4(vColor, 1.0);
}
