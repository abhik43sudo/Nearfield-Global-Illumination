#version 450 core 

uniform usampler1D bitmaskXOR;

out uvec4 bitRay;

void main()
{
   bitRay = 
      texelFetch(bitmaskXOR, int(gl_FragCoord.x), 0)
    ^ texelFetch(bitmaskXOR, int(gl_FragCoord.y)+1, 0);
}