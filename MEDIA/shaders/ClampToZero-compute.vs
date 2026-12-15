#version 450 core

in vec4 vPosition;
in vec2 vTexcoord;

uniform int currentRay;

out vec3 out_texcoord;

void main()
{	
	gl_Position  = vPosition;
	out_texcoord = vec3(vTexcoord, float(currentRay));
}
