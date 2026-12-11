#version 450 core

in vec4 vPosition;

uniform mat4 projectionMatrix;
uniform mat4 modelMatrix;
uniform mat4 viewMatrix;

void main(void)
{
    gl_Position = projectionMatrix *  modelMatrix * viewMatrix * vPosition;
}
