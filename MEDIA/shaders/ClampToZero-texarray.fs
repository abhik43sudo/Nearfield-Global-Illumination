#version 450 core

layout (rgba16f, binding = 0) uniform image2D intermediateBuffer;

in vec2 out_texcoord;

in flat int rayindex;

out vec3 result;

void main()
{	
	ivec3 pos = ivec3(gl_FragCoord.xy, rayindex);

	vec3 texel = imageLoad(intermediateBuffer, pos.xy).xyz;

	result = max(vec3(0), texel);
}
