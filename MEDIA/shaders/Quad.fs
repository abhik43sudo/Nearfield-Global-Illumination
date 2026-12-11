#version 450 core

uniform sampler2D tex;

in vec2 out_texcoord;

out vec4 FragColor;

void main()
{
	FragColor = texture(tex, out_texcoord);
}
