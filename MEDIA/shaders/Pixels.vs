#version 450 core

in vec2 vPosition;

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

void main(void)
{
    vec4 p = vec4(vPosition, 0.0, 1.0);
    gl_Position = projectionMatrix * modelMatrix * viewMatrix * p;
}
