#version 450 core

in vec4 vPosition;
in vec2 vTexcoord;

out vec2 out_texcoord;

uniform mat4 projectionMatrix;
uniform mat4 modelViewMatrix;

void main(void)
{
    gl_Position  = vPosition;
    out_texcoord = vTexcoord;
}
