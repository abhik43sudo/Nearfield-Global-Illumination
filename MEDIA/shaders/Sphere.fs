#version 450 core

in vec2 out_texcoord;

uniform sampler2D texSampler;

out vec4 FragColor;

void main(void)
{
    FragColor = texture(texSampler, out_texcoord);
}
