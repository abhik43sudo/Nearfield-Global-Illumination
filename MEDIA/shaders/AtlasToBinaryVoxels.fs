
#version 450 core

uniform usampler1D bitmask;

in float mappedZ;

out uvec4 result;

void main()
{
   // Set bit in voxel grid
   result = texture(bitmask, mappedZ);
}