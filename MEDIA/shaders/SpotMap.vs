#version 450 core

in vec4 vPosition;
in vec3 vNormal;
in vec2 vTexcoord;
in vec4 vColor;
in vec3 vTangent;

out vec3 P_world;
out vec3 N_world;
out vec3 T_world;

out vec2 out_texcoord;

out vec4 out_color;

out vec3 P;
out vec3 N;

uniform mat4 projectionMatrix;
uniform mat4 viewMatrix;
uniform mat4 modelMatrix;

void main(void)
{
    gl_Position  = projectionMatrix * viewMatrix * modelMatrix * vPosition;
    out_texcoord = vTexcoord;

    out_color    = vColor;
    
    mat4 normalMatrix = transpose(inverse(modelMatrix * viewMatrix));
    
    // transform normal and position to world space
    N_world = mat3(normalMatrix) * vNormal; // normalize in fragment shader
    
    N = (viewMatrix * vec4(N_world, 0)).xyz;
    P_world = (modelMatrix * vPosition).xyz;
    P = (viewMatrix * vec4(P_world, 1.0)).xyz;

    // transform tangent to world space
    T_world = mat3(modelMatrix) * vTangent;
}
