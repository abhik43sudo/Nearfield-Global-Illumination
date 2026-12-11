#version 450 core

in vec4 vPosition;
in vec2 vTexcoord;

uniform int currentRay;

out VS_OUT
{
	vec3 out_texcoord;
} vs_out;

void main()
{	
	gl_Position  = vPosition;
	vs_out.out_texcoord = vec3(vTexcoord, float(currentRay));
}
