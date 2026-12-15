#version 450 core

in vec4 vPosition;
in vec2 vTexcoord;

uniform int currentRay; // index of the current ray to be traced

out VS_OUT
{
    vec2 texcoord;
	flat int rayindex;
} vs_out;

void main()
{	
	gl_Position  = vPosition;
	
	vs_out.texcoord = vTexcoord;
	vs_out.rayindex	= currentRay;
}
