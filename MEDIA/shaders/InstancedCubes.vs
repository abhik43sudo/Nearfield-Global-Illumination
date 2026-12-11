#version 450 core

uniform samplerBuffer tboTranslate;

uniform mat4 projectionMatrix;
uniform mat4 modelMatrix;
uniform mat4 viewMatrix;

in vec4 vPosition;
in vec3 vColor;

uniform vec3 scale;

out vec3 out_color;

void main()
{
	mat4 modelViewMatrix = modelMatrix * viewMatrix;
	
	vec3 translate = texelFetch(tboTranslate, gl_InstanceID).rgb;
	vec4 vertex = vec4((vPosition.xyz * scale + translate), 1.0);
 
	gl_Position = projectionMatrix * modelViewMatrix * vertex;
   	out_color = vColor;
 }

