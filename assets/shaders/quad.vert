#version 430 core

vec2 vertices[6] = 
{
    // Top Left
    vec2(-0.5, 0.5),
    // Bottom Left
    vec2(-0.5, -0.5),
    // Top Right
    vec2(0.5, 0.5),
    // Top Right
    vec2(0.5, 0.5),
    // Bottom Left
    vec2(-0.5, -0.5),
    // Bottom Right
    vec2(0.5, -0.5)
};

void main()
{
    gl_Position = vec4(vertices[gl_VertexID], 1.0, 1.0);
}