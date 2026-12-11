#version 450 core

in vec4 vPosition;

uniform mat4 lightModelViewProjectionMatrix;

void main(void)
{
    // transform into light space
    gl_Position = lightModelViewProjectionMatrix * vPosition; 
}
