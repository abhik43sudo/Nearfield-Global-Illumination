#version 450 core

in vec4 vPosition;
in vec2 vTexcoord;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

out vec2 out_texcoord;

void main()
{	
	gl_Position  = projectionMatrix * modelMatrix * viewMatrix * vPosition;
	out_texcoord = vTexcoord;
}
