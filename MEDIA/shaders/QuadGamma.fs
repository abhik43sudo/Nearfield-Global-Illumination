#version 450 core

in vec2 out_texcoord;

uniform sampler2D tex;

uniform float gammaExponent;

out vec4 FragColor;

void main(void)
{
    FragColor   = pow(texture(tex, out_texcoord.st), vec4(gammaExponent));
    FragColor.a = 1.0;
}
