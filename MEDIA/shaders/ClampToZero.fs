#version 450 core

layout (rgba16f, binding = 0) uniform image2D intermediateBuffer;

in vec2 out_texcoord;

out vec3 result;

void main()
{	
	ivec2 pos = ivec2(gl_FragCoord.xy);

	vec3 texel = imageLoad(intermediateBuffer, pos.xy).xyz;

	result = max(vec3(0), texel);
}
