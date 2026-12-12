#version 450
// Vertex shader: 3 centered vertices with per-vertex color.
// Does not require a vertex buffer; positions and colors are indexed by gl_VertexIndex.

layout(location = 0) out vec3 vColor;

const vec2 kPositions[3] = vec2[3](
    vec2( 0.0, -0.6),  // top center
    vec2( 0.6,  0.6),  // bottom right
    vec2(-0.6,  0.6)   // bottom left
);

const vec3 kColors[3] = vec3[3](
    vec3(1.0, 0.2, 0.2),  // vibrant red
    vec3(0.2, 1.0, 0.2),  // vibrant green
    vec3(0.2, 0.4, 1.0)   // vibrant blue
);

void main() {
    gl_Position = vec4(kPositions[gl_VertexIndex], 0.0, 1.0);
    vColor      = kColors[gl_VertexIndex];
}
