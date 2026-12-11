
#version 450 core

in vec3 P;

out vec4 position; // x y z  1

void main()
{
   // Store world-position in atlas texture
   position = vec4(P, 1);
}
