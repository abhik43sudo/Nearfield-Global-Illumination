#version 450 core

in vec4 vPosition;
in vec2 vTexcoord;

out vec2 out_texcoord;

void main(void)
{
    gl_Position  = vPosition;

    out_texcoord = vTexcoord;
}
