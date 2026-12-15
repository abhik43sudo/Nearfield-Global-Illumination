#version 450 core

in vec4 vPosition;
in vec2 vTexcoord;

uniform int currentRay;

out vec2 out_texcoord;
out flat int rayindex;


void main()
{	
	gl_Position  = vPosition;
	out_texcoord = vTexcoord;
	rayindex	 = currentRay;
}
