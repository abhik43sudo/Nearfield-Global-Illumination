#version 450 core

layout (rgba16f, binding = 0) uniform image2D inImage;

in vec2 out_texcoord;

out vec4 FragColor;

void main(void)
{
    FragColor = imageLoad(inImage, ivec2(gl_FragCoord.st));
}
