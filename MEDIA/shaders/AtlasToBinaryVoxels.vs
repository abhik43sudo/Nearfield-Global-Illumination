
#version 450 core

uniform sampler2D textureAtlas; // contains positions in world space

uniform mat4 viewProjMatrixVoxelCam;

in vec2 vPosition;

out float mappedZ;

void main ()
{ 
   // Incoming vertices have positions in the range of
   // [0..atlasWidth-1]x[0..atlasHeight-1].
   // Fetch world space position from atlas.
   vec3 pos3D = texelFetch(textureAtlas, ivec2(vPosition.xy), 0).rgb;

   // Transform into voxel grid coordinates
   gl_Position = viewProjMatrixVoxelCam * vec4(pos3D, 1.0); 
  
   // Map z-coordinate to [0,1]
   mappedZ = gl_Position.z * 0.5 + 0.5;   
}
