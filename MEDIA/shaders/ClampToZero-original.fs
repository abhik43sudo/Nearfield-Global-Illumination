#version 450 core

uniform sampler2D tex;

in vec2 out_texcoord;

out vec3 result;

void main()
{
	result = max(vec3(0), texture(tex, out_texcoord.st).rgb);
}
