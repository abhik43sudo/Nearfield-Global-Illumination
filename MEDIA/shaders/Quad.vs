#version 450 core

uniform mat4 projectionMatrix;
uniform mat4 modelMatrix;
uniform mat4 viewMatrix;

in vec4 vPosition;
in vec2 vTexcoord;

out vec2 out_texcoord;

void main()
{	
	gl_Position = projectionMatrix * viewMatrix * modelMatrix * vPosition;
	out_texcoord = vTexcoord;
}
