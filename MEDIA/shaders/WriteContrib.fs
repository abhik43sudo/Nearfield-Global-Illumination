#version 450 core

uniform sampler2D tex;
uniform float contrib;

in vec2 out_texcoord;

out vec3 result;


void main()
{
	result = texture2D(tex, out_texcoord.st).rgb * contrib;
}
