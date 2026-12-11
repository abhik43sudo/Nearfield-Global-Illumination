#version 450 core

layout(location = 0) in vec3 inputPosition; 
layout(location = 1) in vec2 inputTexCoords; 
layout(location = 4) in vec3 inputColor; 

out VS_Output
{
  vec2 texCoords;
  vec3 color;
} outputVS;

void main()
{
  gl_Position         = vec4(inputPosition, 1.0);
  outputVS.texCoords  = inputTexCoords;
  outputVS.color      = inputColor;
}

