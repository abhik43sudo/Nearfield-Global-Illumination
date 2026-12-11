#version 450 core

in vec2 out_texcoord;

uniform sampler2D tex_sampler;

out vec4 FragColor;

void main()
{
    float depth = texture(tex_sampler, out_texcoord).r;
    FragColor   = vec4(vec3(depth), 1.0);
}
