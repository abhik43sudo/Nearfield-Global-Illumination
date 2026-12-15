#version 450 core

in vec4 vPosition;
in vec2 vTexcoord;

uniform int currentRay;

out VS_OUT
{
	vec2 out_texcoord;
	flat int rayindex;
} vs_out;

void main()
{	
	gl_Position  = vPosition;
	vs_out.out_texcoord = vTexcoord;
	vs_out.rayindex	    = currentRay;
}
