#version 450 core

uniform sampler2D diffuseTexture;
uniform sampler2D colorTexture;
uniform sampler2D normalMapTexture;

layout (location = 0) out vec4 position;
layout (location = 1) out vec4 normal;
layout (location = 2) out vec4 material; // rhoDiffuse / PI

in VS_Output
{
  vec3 position;
  vec3 eyePosition;
  vec2 texCoords;
  vec3 normal;
  vec3 tangent;
  vec3 bitangent;
} inputFS;

void main(void)
{
    // POSITION
    position        = vec4(inputFS.position, abs(inputFS.eyePosition.z)/*length(P_eye)*/);


    // NORMAL
    mat3 tangentMatrix;
    tangentMatrix[0]    = normalize(inputFS.tangent);
    tangentMatrix[1]    = normalize(inputFS.bitangent);
    tangentMatrix[2]    = normalize(inputFS.normal);
    
    vec3 bump           = texture(normalMapTexture, inputFS.texCoords).xyz*2.0-1.0;
    bump                = tangentMatrix*bump;
    bump                = normalize(bump);

    normal          = vec4(bump, 0.0);


    // MATERIAL
    material.rgb    =  texture(diffuseTexture, inputFS.texCoords).rgb // Lambert BRDF
                        / 3.14159265359     // PI
                        * pow(texture2D(colorTexture, inputFS.texCoords.xy).rgb, vec3(2.2));

    material.a      = texture(diffuseTexture, inputFS.texCoords).a;
}
