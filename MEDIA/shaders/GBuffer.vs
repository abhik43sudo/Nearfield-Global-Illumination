#version 450 core

in vec3 vPosition;
in vec3 vNormal;
in vec4 vTangent;
in vec2 vTexcoord;

uniform mat4 projectionMatrix;
uniform mat4 modelViewMatrix;
uniform mat4 inverseViewMatrix;

out VS_Output
{
  vec3 position;
  vec3 eyePosition;
  vec2 texCoords;
  vec3 normal;
  vec3 tangent;
  vec3 bitangent;
} outputVS;

void main(void)
{
    vec4 positionWS = vec4(vPosition, 1.0);
    gl_Position  = projectionMatrix * modelViewMatrix *  positionWS;

    vec4 camPos =  modelViewMatrix *  positionWS;
    outputVS.eyePosition = camPos.xyz;
    outputVS.position = (inverseViewMatrix * camPos).xyz;

    outputVS.texCoords  = vTexcoord;
    outputVS.normal     = vNormal;
    outputVS.tangent    = vTangent.xyz;
    outputVS.bitangent  = cross(vNormal, vTangent.xyz)*vTangent.w; 
}
