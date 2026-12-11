#version 450 core

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;    

out vec3 P;

in vec4 vPosition; // used vec4
in vec2 vAtlasTexcoord; // atlas texcoords

void main()
{	
    mat4 modelViewMatrix = modelMatrix * viewMatrix;

    // Transform atlas texture coordinate into NDC
	gl_Position = vec4((vAtlasTexcoord.xy * 2.0) - vec2(1.0), 0.0, 1.0);

	// Pass world-space position to fragment shader
	P = (modelViewMatrix * vPosition).xyz;
}
