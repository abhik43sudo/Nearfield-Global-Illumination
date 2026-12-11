#version 450 core

in vec4 vPosition;
in vec2 vTexcoord;

uniform mat4 projectionMatrix;
uniform mat4 modelMatrix;
uniform mat4 viewMatrix;

out vec2 out_texcoord;

void main(void)
{
    gl_Position = projectionMatrix * viewMatrix * modelMatrix * vPosition;
    out_texcoord = vTexcoord;
}
